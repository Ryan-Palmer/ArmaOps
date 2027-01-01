#include "armaops.h"

#include <math.h>

#define MILS_PER_HALF_CIRCLE 3200.0

double ao_mils_to_radians(double mils)
{
    return mils * (AO_PI / MILS_PER_HALF_CIRCLE);
}

double ao_radians_to_mils(double radians)
{
    return nearbyint(radians * (MILS_PER_HALF_CIRCLE / AO_PI));
}

double ao_wrap(double radians)
{
    double wrapped = fmod(radians, 2.0 * AO_PI);
    if (wrapped < 0.0) {
        wrapped += 2.0 * AO_PI;
    }
    /* Adding 2 pi to a tiny negative number can round up to 2 pi itself. */
    return wrapped < 2.0 * AO_PI ? wrapped : 0.0;
}

double ao_radians_to_bearing_mils(double radians)
{
    /* Just short of a full circle rounds to 6400, which is 0. */
    double mils = ao_radians_to_mils(ao_wrap(radians));
    return mils < 2.0 * MILS_PER_HALF_CIRCLE ? mils : 0.0;
}

ao_polar ao_to_polar(ao_point origin, ao_point target)
{
    double east = target.east - origin.east;
    double north = target.north - origin.north;
    double rise = target.height - origin.height;
    double ground = hypot(east, north);
    ao_polar polar;

    polar.azimuth = ao_wrap(atan2(east, north));
    polar.elevation = atan2(rise, ground);
    polar.distance = hypot(ground, rise);
    return polar;
}

ao_point ao_from_polar(ao_point origin, ao_polar polar)
{
    double ground = polar.distance * cos(polar.elevation);
    ao_point point;

    point.east = origin.east + ground * sin(polar.azimuth);
    point.north = origin.north + ground * cos(polar.azimuth);
    point.height = origin.height + polar.distance * sin(polar.elevation);
    return point;
}

ao_point ao_observer_correction(ao_point observer, ao_point target,
                                double d_azimuth, double d_elevation,
                                double d_distance)
{
    ao_polar polar = ao_to_polar(observer, target);

    polar.azimuth += d_azimuth;
    polar.elevation += d_elevation;
    polar.distance += d_distance;
    return ao_from_polar(observer, polar);
}

/* `climb` is v^2 plus or minus the root of the discriminant, so that
 * tan(elevation) = climb / (g * range). */
static ao_trajectory trajectory(double speed, double range, double climb)
{
    double run = AO_GRAVITY * range;
    ao_trajectory t;

    t.elevation = atan2(climb, run);
    t.time_of_flight = hypot(run, climb) / (AO_GRAVITY * speed);
    t.impact_angle = atan2(AO_GRAVITY * t.time_of_flight
                               - speed * sin(t.elevation),
                           speed * cos(t.elevation));
    return t;
}

int ao_solve(double speed, double range, double rise,
             ao_trajectory *low, ao_trajectory *high)
{
    double v2, discriminant, root;

    /* Written so that NaN fails too. */
    if (!(speed > 0.0) || !(range >= 0.0) || !isfinite(speed)
        || !isfinite(range) || !isfinite(rise)) {
        return 0;
    }

    v2 = speed * speed;
    discriminant = v2 * v2
        - AO_GRAVITY * (AO_GRAVITY * range * range + 2.0 * rise * v2);
    if (!(discriminant >= 0.0)) {
        return 0;
    }

    root = sqrt(discriminant);
    *low = trajectory(speed, range, v2 - root);
    *high = trajectory(speed, range, v2 + root);
    return 1;
}

int ao_weapon_valid(const ao_weapon *weapon)
{
    size_t i;

    if (weapon->charge_count == 0
        || !(weapon->min_elevation <= weapon->max_elevation)) {
        return 0;
    }
    for (i = 0; i < weapon->charge_count; ++i) {
        if (!(weapon->charge_speeds[i] >= 0.0)) {
            return 0;
        }
    }
    return 1;
}

int ao_elevation_allowed(const ao_weapon *weapon, double elevation)
{
    return elevation >= weapon->min_elevation
        && elevation <= weapon->max_elevation;
}

size_t ao_fire_solutions(const ao_weapon *weapon,
                         ao_point battery, ao_point target,
                         ao_solution *out, size_t capacity)
{
    double range = hypot(target.east - battery.east,
                         target.north - battery.north);
    double rise = target.height - battery.height;
    size_t count = 0;
    size_t i;

    for (i = 0; i < weapon->charge_count; ++i) {
        double speed = weapon->charge_speeds[i];
        ao_trajectory paths[2];
        int arc;

        if (!ao_solve(speed, range, rise, &paths[AO_LOW], &paths[AO_HIGH])) {
            continue;
        }
        for (arc = AO_LOW; arc <= AO_HIGH; ++arc) {
            if (!ao_elevation_allowed(weapon, paths[arc].elevation)) {
                continue;
            }
            if (count < capacity) {
                out[count].speed = speed;
                out[count].arc = (ao_arc)arc;
                out[count].trajectory = paths[arc];
            }
            ++count;
        }
    }
    return count;
}

/* ArmaOps core: artillery fire solutions.
 *
 * C99 and the standard maths library only. No allocation, no global state.
 * All angles are radians, all distances metres, all times seconds.
 * MATHS.md explains the formulas.
 */
#ifndef ARMAOPS_H
#define ARMAOPS_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define AO_PI      3.14159265358979323846
#define AO_GRAVITY 9.80665

/* A position on the map. */
typedef struct {
    double east;
    double north;
    double height;
} ao_point;

/* A position as seen from somewhere else. */
typedef struct {
    double azimuth;   /* clockwise from north */
    double elevation; /* above horizontal */
    double distance;  /* straight line, not ground distance */
} ao_polar;

/* One path a shell can take to the target. */
typedef struct {
    double elevation;      /* barrel angle above horizontal */
    double time_of_flight;
    double impact_angle;   /* below horizontal; negative if still climbing */
} ao_trajectory;

typedef enum {
    AO_LOW,  /* direct fire */
    AO_HIGH  /* indirect fire */
} ao_arc;

typedef struct {
    double min_elevation;
    double max_elevation;
    const double *charge_speeds; /* muzzle velocities, metres per second */
    size_t charge_count;
} ao_weapon;

typedef struct {
    double speed; /* muzzle velocity of the charge to use */
    ao_arc arc;
    ao_trajectory trajectory;
} ao_solution;

/* NATO mils: 6400 to a circle. Conversion to mils rounds to a whole mil. */
double ao_mils_to_radians(double mils);
double ao_radians_to_mils(double radians);

/* Brings an angle into the range 0 to 2 pi. Use it for bearings. */
double ao_wrap(double radians);

/* A bearing in whole NATO mils, 0 to 6399. */
double ao_radians_to_bearing_mils(double radians);

ao_polar ao_to_polar(ao_point origin, ao_point target);
ao_point ao_from_polar(ao_point origin, ao_polar polar);

/* Moves a target by an observer's correction: the change in bearing,
 * elevation and distance as the observer sees it. */
ao_point ao_observer_correction(ao_point observer, ao_point target,
                                double d_azimuth, double d_elevation,
                                double d_distance);

/* Both paths to a target `range` metres away along the ground and `rise`
 * metres above the gun (negative if below). Returns 1 and fills `low` and
 * `high` if the target can be reached, otherwise 0 and leaves them alone. */
int ao_solve(double speed, double range, double rise,
             ao_trajectory *low, ao_trajectory *high);

/* 1 if there is at least one charge, no speed is negative and the minimum
 * elevation is not above the maximum. */
int ao_weapon_valid(const ao_weapon *weapon);

/* 1 if the elevation is within the weapon's limits, inclusive. */
int ao_elevation_allowed(const ao_weapon *weapon, double elevation);

/* Every charge and arc that the weapon can use to hit the target, in charge
 * order, low arc before high. Writes at most `capacity` entries to `out` and
 * returns how many there are in total (never more than 2 * charge_count). */
size_t ao_fire_solutions(const ao_weapon *weapon,
                         ao_point battery, ao_point target,
                         ao_solution *out, size_t capacity);

#ifdef __cplusplus
}
#endif

#endif

/* Runs cases.txt against the library, then checks that every trajectory the
 * library finds really does pass through its target. */
#include "armaops.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define MAX_CHARGES 16

static int checks;
static int failures;
static int line_number;

static void check(int ok, const char *what)
{
    ++checks;
    if (!ok) {
        ++failures;
        if (line_number) {
            printf("FAIL cases line %d: %s\n", line_number, what);
        } else {
            printf("FAIL: %s\n", what);
        }
    }
}

static void check_near(double actual, double expected, double tolerance,
                       const char *what)
{
    int ok = fabs(actual - expected) <= tolerance;

    check(ok, what);
    if (!ok) {
        printf("     expected %.12g, got %.12g\n", expected, actual);
    }
}

static void check_point(ao_point actual, double east, double north,
                        double height)
{
    check_near(actual.east, east, 1e-6, "east");
    check_near(actual.north, north, 1e-6, "north");
    check_near(actual.height, height, 1e-6, "height");
}

static void check_trajectory(ao_trajectory t, const double *expected)
{
    check_near(t.elevation, expected[0], 1e-8, "elevation");
    check_near(t.time_of_flight, expected[1], 1e-6, "time of flight");
    check_near(t.impact_angle, expected[2], 1e-8, "impact angle");
}

static int run_cases(const char *path)
{
    static double speeds[MAX_CHARGES];
    ao_weapon weapon = {0.0, 0.0, speeds, 0};
    ao_solution found[2 * MAX_CHARGES];
    size_t found_count = 0, expected_count = 0, next = 0;
    char line[512];
    FILE *file = fopen(path, "r");

    if (!file) {
        printf("Cannot open %s\n", path);
        return 0;
    }

    while (fgets(line, sizeof line, file)) {
        char word[32], arc[8];
        double v[9];
        int used = 0;
        const char *rest;

        ++line_number;
        if (sscanf(line, "%31s%n", word, &used) != 1 || word[0] == '#') {
            continue;
        }
        rest = line + used;

        if (!strcmp(word, "unreachable") || !strcmp(word, "reachable")) {
            ao_trajectory low, high;
            if (sscanf(rest, "%lf %lf %lf", &v[0], &v[1], &v[2]) != 3) {
                check(0, "bad line");
                continue;
            }
            check(ao_solve(v[0], v[1], v[2], &low, &high)
                      == (word[0] == 'r'), word);
        } else if (!strcmp(word, "solve")) {
            ao_trajectory low, high;
            if (sscanf(rest, "%lf %lf %lf %lf %lf %lf %lf %lf %lf",
                       &v[0], &v[1], &v[2], &v[3], &v[4], &v[5],
                       &v[6], &v[7], &v[8]) != 9
                || !ao_solve(v[0], v[1], v[2], &low, &high)) {
                check(0, "bad line or no solution");
                continue;
            }
            check_trajectory(low, &v[3]);
            check_trajectory(high, &v[6]);
        } else if (!strcmp(word, "weapon")) {
            double min, max;
            int n = 0;
            if (sscanf(rest, "%lf %lf%n", &min, &max, &n) != 2) {
                check(0, "bad line");
                continue;
            }
            weapon.min_elevation = ao_mils_to_radians(min);
            weapon.max_elevation = ao_mils_to_radians(max);
            weapon.charge_count = 0;
            rest += n;
            while (weapon.charge_count < MAX_CHARGES
                   && sscanf(rest, "%lf%n", &speeds[weapon.charge_count], &n)
                          == 1) {
                ++weapon.charge_count;
                rest += n;
            }
        } else if (!strcmp(word, "fire")) {
            ao_point battery, target;
            unsigned count;
            check(next == expected_count, "sol lines missing above");
            if (sscanf(rest, "%lf %lf %lf %lf %lf %lf %lf %u",
                       &battery.east, &battery.north, &battery.height,
                       &target.east, &target.north, &target.height,
                       &v[0], &count) != 8) {
                check(0, "bad line");
                continue;
            }
            found_count = ao_fire_solutions(&weapon, battery, target, found,
                                            2 * MAX_CHARGES);
            expected_count = count;
            next = 0;
            check(found_count == expected_count, "number of solutions");
            check_near(ao_radians_to_mils(
                           ao_to_polar(battery, target).azimuth),
                       v[0], 0.0, "bearing");
        } else if (!strcmp(word, "sol")) {
            if (sscanf(rest, "%lf %7s %lf %lf",
                       &v[0], arc, &v[1], &v[2]) != 4) {
                check(0, "bad line");
                continue;
            }
            if (next < found_count) {
                const ao_solution *s = &found[next];
                check_near(s->speed, v[0], 0.0, "charge speed");
                check(s->arc == (!strcmp(arc, "high") ? AO_HIGH : AO_LOW),
                      "arc");
                check_near(ao_radians_to_mils(s->trajectory.elevation),
                           v[1], 0.0, "elevation in mils");
                check_near(s->trajectory.time_of_flight, v[2], 1e-6,
                           "time of flight");
            }
            ++next;
        } else if (!strcmp(word, "spot")) {
            ao_point observer;
            ao_polar sighting;
            if (sscanf(rest, "%lf %lf %lf %lf %lf %lf %lf %lf %lf",
                       &observer.east, &observer.north, &observer.height,
                       &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]) != 9) {
                check(0, "bad line");
                continue;
            }
            sighting.azimuth = ao_mils_to_radians(v[0]);
            sighting.elevation = ao_mils_to_radians(v[1]);
            sighting.distance = v[2];
            check_point(ao_from_polar(observer, sighting), v[3], v[4], v[5]);
        } else if (!strcmp(word, "correct")) {
            ao_point observer, target;
            if (sscanf(rest, "%lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf",
                       &observer.east, &observer.north, &observer.height,
                       &target.east, &target.north, &target.height,
                       &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]) != 12) {
                check(0, "bad line");
                continue;
            }
            check_point(ao_observer_correction(observer, target,
                                               ao_mils_to_radians(v[0]),
                                               ao_mils_to_radians(v[1]),
                                               v[2]),
                        v[3], v[4], v[5]);
        } else {
            check(0, "unknown kind of line");
        }
    }
    check(next == expected_count, "sol lines missing at end");
    fclose(file);
    line_number = 0;
    return 1;
}

/* Fly the shell for the stated time and see where it ends up. */
static void check_flight(double speed, double range, double rise,
                         ao_trajectory t)
{
    double across = speed * cos(t.elevation);
    double up = speed * sin(t.elevation);
    double time = t.time_of_flight;

    check_near(across * time, range, 1e-6, "flight: range");
    check_near(up * time - 0.5 * AO_GRAVITY * time * time, rise, 1e-6,
               "flight: height");
    check_near(t.impact_angle,
               atan2(AO_GRAVITY * time - up, across), 1e-6,
               "flight: impact angle");
}

static void run_flights(void)
{
    static const double speeds[] = {50, 96.8, 141.9, 299, 810};
    size_t s;
    int r, h;

    for (s = 0; s < sizeof speeds / sizeof speeds[0]; ++s) {
        for (r = 0; r <= 20000; r += 50) {
            for (h = -1000; h <= 1000; h += 100) {
                ao_trajectory low, high;
                if (ao_solve(speeds[s], r, h, &low, &high)) {
                    check_flight(speeds[s], r, h, low);
                    check_flight(speeds[s], r, h, high);
                }
            }
        }
    }
}

int main(int argc, char **argv)
{
    if (!run_cases(argc > 1 ? argv[1] : "cases.txt")) {
        return 1;
    }
    run_flights();
    printf("%d checks, %d failed\n", checks, failures);
    return failures ? 1 : 0;
}

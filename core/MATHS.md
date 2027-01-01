# The maths

Enough to rebuild the core in any language. Angles are radians, distances
metres, times seconds.

## Coordinates and angles

- A position is `east`, `north`, `height`.
- A bearing is measured clockwise from north: `atan2(east, north)`.
- NATO mils: 6400 to a circle, so `radians = mils * pi / 3200`.

## Seen from somewhere else (polar)

From an origin to a target, with `de`, `dn`, `dh` the differences:

    ground    = hypot(de, dn)
    azimuth   = atan2(de, dn), brought into 0 .. 2 pi
    elevation = atan2(dh, ground)
    distance  = hypot(ground, dh)          (straight line)

And back again:

    ground = distance * cos(elevation)
    east   = origin.east   + ground * sin(azimuth)
    north  = origin.north  + ground * cos(azimuth)
    height = origin.height + distance * sin(elevation)

**Observer correction:** express the current target in polar form from the
observer, add the changes in azimuth, elevation and distance, and convert back.

## Trajectories

The model is a shell under constant gravity `g = 9.80665` with no air
resistance or wind. With muzzle speed `v`, elevation `a`:

    x(t) = v cos(a) t
    y(t) = v sin(a) t - g t^2 / 2

We want the shell at ground distance `R` and height `h` (target height minus
gun height). Eliminating `t` and using `1/cos^2(a) = 1 + tan^2(a)` gives a
quadratic in `tan(a)`, whose discriminant is

    D = v^4 - g (g R^2 + 2 h v^2)

If `D < 0` the target is out of reach. Otherwise, with `c = v^2 - sqrt(D)` for
the low (direct) arc and `c = v^2 + sqrt(D)` for the high (indirect) arc:

    elevation      = atan2(c, g R)
    time of flight = hypot(g R, c) / (g v)
    impact angle   = atan2(g t - v sin(a), v cos(a))

The time of flight is `R / (v cos(a))` with `cos(a) = g R / hypot(g R, c)`
substituted, which also works when `R = 0`. The impact angle is how far below
horizontal the shell is travelling when it arrives. It is negative when a low
shot reaches a higher target while still climbing. On level ground it equals
the elevation.

**Do not** find the time of flight by solving `y(t) = h` and taking the later
root: on that climbing shot the shell reaches the target at the earlier one.

## Fire solutions

For each charge speed of the weapon, take both arcs and keep those whose
elevation lies within the weapon's limits.

# Comments of tools/capture/releases/v0_3_0/shoot.sh

Raw material, not published: the comments removed from `tools/capture/releases/v0_3_0/shoot.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Records the footage of the v0.3.0 video with the directed Evo build (../v0_2_0/director.patch,
````

Before: `set -eu`

## Line 3

````bash
# applied by footage.sh): every shot is 1920x1080 at 30 frames per second, with a JSON line per
````

Before: `set -eu`

## Line 4

````bash
# frame of where its subject is on screen. Usage: shoot.sh KINETRA_EVO [SHOT...]
````

Before: `set -eu`

## Line 30

````bash
# name seconds evo-args...
````

Before: `local name=$1 seconds=$2`

## Line 37

````bash
# Bodies (#652): a group streams past a rock in slow motion, a quarter of real time, so the
````

Before: `take stream "follow=point at=0.07,-14.32 zoom=0:72,360:56 speed=0:0.25 smooth=2 frames=480" --load-world "$dir/stream.world" --seconds 20 --speed 1`

## Line 38

````bash
# drawing between ticks, the gait, the lean into the turn and the swing of a tail show.
````

Before: `take stream "follow=point at=0.07,-14.32 zoom=0:72,360:56 speed=0:0.25 smooth=2 frames=480" --load-world "$dir/stream.world" --seconds 20 --speed 1`

## Line 41

````bash
# Energy flows (#653): the release's world under --ecology flow from the start of its ninth minute, the
````

Before: `world energy 480 --graduates --habitat open --settle --hunters demo --ecology flow --seed 1`

## Line 42

````bash
# morning of its third day, with the statistics on. A hunter is followed at four times real time through
````

Before: `world energy 480 --graduates --habitat open --settle --hunters demo --ecology flow --seed 1`

## Line 43

````bash
# the minute, slowing to real time as the flows panel turns over at 540 s and shows it whole: light
````

Before: `world energy 480 --graduates --habitat open --settle --hunters demo --ecology flow --seed 1`

## Line 44

````bash
# taken, plants, grazers and hunters, with the litter, soil and heat beside them.
````

Before: `world energy 480 --graduates --habitat open --settle --hunters demo --ecology flow --seed 1`

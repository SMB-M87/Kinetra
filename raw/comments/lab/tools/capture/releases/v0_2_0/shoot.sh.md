# Comments of tools/capture/releases/v0_2_0/shoot.sh

Raw material, not published: the comments removed from `tools/capture/releases/v0_2_0/shoot.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Records the footage of the v0.2.0 video with the directed Evo build (director.patch): every
````

Before: `set -eu`

## Line 3

````bash
# shot is 1920x1080 at 30 frames per second, with a JSON line per frame of where its subject
````

Before: `set -eu`

## Line 4

````bash
# and the camps nearby are on screen. Usage: shoot.sh KINETRA_EVO [SHOT...]
````

Before: `set -eu`

## Line 30

````bash
# name seconds evo-args...
````

Before: `local name=$1 seconds=$2`

## Line 39

````bash
# The cold open: a cart puller at an industrial camp, the camera pulls back to reveal the camp.
````

Before: `take cold "follow=miner zoom=0:78,120:78,420:38 smooth=3 frames=480" --load-world "$dir/industrial.world" --seconds 32 --speed 2`

## Line 41

````bash
# One grazer, close, then the whole meadow.
````

Before: `take meadow "follow=grazer zoom=0:64,300:64,560:24 smooth=2 frames=900" --seed 3 --hunters demo --seconds 32 --speed 1`

## Line 43

````bash
# The first fire of seed 1, at 101.3 simulated seconds.
````

Before: `take fire "follow=camp_fire tribe=0 subject=carrier_far subject_at=200 offset=6,1 zoom=0:44,480:60,700:60 smooth=4 frames=760" --load-world "$dir/early.world" --seconds 26 --speed 1`

## Line 45

````bash
# The clock: the same tribe from its first minutes, sped up from real time to 90 times it.
````

Before: `take clock "follow=none zoom=0:40,190:40,480:27 speed=0:1,190:1,400:90 smooth=2 frames=1230" --load-world "$dir/early.world" --seconds 3000 --speed 1`

## Line 47

````bash
# A grazer that knows every craft.
````

Before: `take knower "follow=knower zoom=0:62 smooth=3 speed=0:1.5 frames=600" --load-world "$dir/industrial.world" --seconds 30 --speed 1`

## Line 49

````bash
# The industrial camp: kiln, field, engine, huts and mine.
````

Before: `take industry "follow=camp_industry zoom=0:30,540:44 smooth=4 frames=540" --load-world "$dir/industrial.world" --seconds 54 --speed 3`

## Line 51

````bash
# The open world at minute ten, and the same world at minute twenty.
````

Before: `take open "follow=camp_fire zoom=0:40,120:40,480:11 smooth=2 frames=660" --open-world --seconds 36 --speed 2`

## Line 54

````bash
# The brain inspector: a click selects the creature and locks the camera on it, then it is named.
````

Before: `take brain "follow=carrier zoom=0:40,60:52 smooth=3 select=24 name=54 type=66 frames=960" --open-world --seconds 33 --speed 1`

## Line 56

````bash
# The hand.
````

Before: `take hand "follow=carrier zoom=0:56 smooth=3 feed=180,300 frames=480" --open-world --seconds 16 --speed 1`

## Line 58

````bash
# The rift with tools, and food in patches.
````

Before: `take rift "follow=none zoom=0:15 frames=420" --school demo --seed 7 --habitat rift --experience --tools --seconds 112 --speed 8`

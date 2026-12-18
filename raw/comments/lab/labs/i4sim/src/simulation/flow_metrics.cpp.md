# Comments of labs/i4sim/src/simulation/flow_metrics.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/flow_metrics.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
// namespace
````

Before: `FlowMetrics::FlowMetrics(FlowLimits limits)`

## Line 51

````cpp
// Progress is measured against the best distance so far, not the latest one, so
````

Before: `if (!track.active || kinetra::distance(track.destination, mover.destination) > 0 || arriving ||`

## Line 52

````cpp
// moving back and forth without getting closer counts as no progress. A new goal
````

Before: `if (!track.active || kinetra::distance(track.destination, mover.destination) > 0 || arriving ||`

## Line 53

````cpp
// or the final approach starts a fresh measurement.
````

Before: `if (!track.active || kinetra::distance(track.destination, mover.destination) > 0 || arriving ||`

## Line 64

````cpp
// Simulated time as the simulation counts it, tick by tick at each step, so that a window
````

Before: `windows_.observe(samples_, simulation.time());`

## Line 65

````cpp
// boundary falls on the tick it should.
````

Before: `windows_.observe(samples_, simulation.time());`

## Line 77

````cpp
// namespace i4sim
````

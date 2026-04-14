# Positron-Iron Spectrometer (Geant4)

A simple Geant4 simulation for a 100 MeV **positron** beam on a thin **iron** target with a downstream **dipole magnet** and **two spectrometer arms** (−15° and +11°). It records **events**, **outgoing particles** leaving the target (filtered to e+, e−, p, n, γ), and **hits** on silicon trackers into a **ROOT** file.

## Geometry (hard-coded in `include/Constants.hh`)
- **World**: 10 m × 10 m × 10 m (vacuum)
- **Target**: Fe, thickness **0.05 mm**, centered at **z = 0**
- **Beam**: e⁺, **100 MeV**, uniform circular spot radius **2 mm**, starting at **z = −1 mm**, along +z
- **Magnet field region**: box aperture **1 m × 1 m × 1 m**, placed from **z = 1 m** to **z = 2 m**
  - Uniform **dipole field**: \( B_y = \frac{BDL}{L} = \frac{0.068\,\mathrm{T\cdot m}}{1\,\mathrm{m}} = 0.068\,\mathrm{T} \)
- **Spectrometers**: two arms at **−15°** and **+11°** (rotation about **y**)
  - First plane center is **2 m along each arm direction** from the **magnet center** (z=1.5 m)
  - **4 Si planes per arm**, spacing **0.5 m** along arm direction
  - Plane size: **height 1 m**, **widths** per plane = 0.5 m, 0.6 m, 0.7 m, 0.8 m; **thickness** 0.3 mm

## Output (ROOT `sim.root`)
- **Run** (single entry): `events`, `macro`, `phys`, `seed1`, `seed2`
- **Events**: `eventID`, `beamE` (MeV), `beamX` (mm), `beamY` (mm), `nOutgoing`, `hits[8]`
- **Outgoing** (PDG-filtered to e+, e−, p, n, γ): `eventID`, `trackID`, `pdg`, `E`, `px`, `py`, `pz`, `vx`, `vy`, `vz`
- **Hits**: `eventID`, `armID`, `planeID`, `trackID`, `pdg`, `edep`, `time`, `gx`, `gy`, `gz`, `lx`, `ly`, `lz`

> You can **match hits to outgoing** particles via `(eventID, trackID)`.

## Prerequisites
- **Geant4** (built with UI & visualization): e.g. 11.x
- **ROOT** (RIO/Tree components)
- CMake ≥ 3.16
- C++17 compiler

Make sure your environment sets `Geant4_DIR` and `ROOT_DIR` or that these packages are discoverable by CMake.

## Build
```bash
git clone <this-project>
cd PositronIronSpectrometer
mkdir build && cd build
cmake .. \
  -DGeant4_DIR=/path/to/geant4/lib/Geant4-11.x.x \
  -DROOT_DIR=/path/to/root
make -j

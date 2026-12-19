# Introduction Video

[![Video Label](http://img.youtube.com/vi/LeH1Bvwoasw/0.jpg)](https://youtu.be/LeH1Bvwoasw)

---

# TEM-Geant4

[한국어](README.ko.md) | English

A five-lens transmission electron microscope (TEM) model implemented in Geant4. The model uses effective focal lengths to calculate a Gaussian magnetic field for each lens bore and tracks electrons from a point source to a silicon detector.

The model was adapted from the example provided at the 13th International Geant4 Tutorial in Korea, held November 30–December 4, 2026. [Base code `examplekorea`](https://github.com/asytov00/examplekorea)

**Current version v1.0.00**

---

## Column layout

![Side view of the TEM column. Arrows follow the electron beam from the point source through five lenses, past the tungsten target position, to the silicon detector.](docs/tem-column.png)

*The beam envelope narrows from `Lens2` to `Lens3`, maintains its narrow width past the target, and expands from `Lens4` to `Lens5`.*

---

## Geant4 model views

<details>
<summary>Show model views</summary>

<img src="docs/beam_line-2.png" alt="Geant4 GUI view of the TEM model">

- TEM model displayed in the Geant4 GUI

<img src="docs/beam_line-3.png" alt="Lens4, Lens5, and the detector viewed from the F-shaped target">

- View of `Lens4`, `Lens5`, and the detector from the F-shaped target

<img src="docs/beam_line-4.png" alt="Lens arrangement viewed from the yellow electron source">

- Lens arrangement viewed from the electron source, shown in yellow

</details>

---

## Example simulation results

<details>
<summary>Show results from the original F target</summary>

<img src="docs/coordinate_shape.png" alt="Polygon coordinates for the F-shaped target" width="300">

- Polygon defining the F-shaped target

<img src="docs/beam_line-1.png" alt="Side view of a 4,000-electron simulation with the F-shaped target">

- Side view of a 4,000-electron run with the F-shaped target

<img src="docs/beam_F-1.png" alt="Results of a 4,000-electron run with the F-shaped target">

- Results of a 4,000-electron run with the F-shaped target

<img src="docs/beam_F-2.png" alt="Results of a 4,000-electron run with the F-shaped outline marked">

- Results of the 4,000-electron run with the F-shaped outline marked

<img src="docs/beam_F-3.png" alt="Detector energy-deposition map for the F-shaped target">

- Detector energy-deposition map for the F-shaped target, exported as an image

</details>

---


<details>
<summary>Show results from the material-patterned object</summary>
<img src="docs/speaki-3.png" alt="Original Pattern image">

- Original Pattern Image - 1

<img src="docs/speaki_detector.png" alt="Detection image">

- Detector energy-deposition map for "Original Pattern Image - 1"


<img src="docs/pump-1.png" alt="Original Pattern image">

- Original Pattern Image - 2

<img src="docs/pump_detector.png" alt="Original Pattern image">

- Detector energy-deposition map for "Original Pattern Image - 2"
</details>

---

Electrons start on the optical axis and travel toward negative `z`. The default source emits 200 keV electrons uniformly in solid angle inside a cone with a 2.43° half-angle. The nominal beam radius at the target is 23 mm. The projection stage has a nominal magnification of 8×. [Geant4 General Particle Source](https://geant4.web.cern.ch/documentation/dev/bfad_html/ForApplicationDevelopers/GettingStarted/generalParticleSource.html)

| Lens | Role | Effective focal length (mm) | Gaussian width σ (mm) | Peak field B₀ (mT, approx.) |
| --- | --- | ---: | ---: | ---: |
| `Lens1` | Collimate the conical beam from the point source | 1200 | 100 | 7.276 |
| `Lens2` | Converge the parallel beam | 1550 | 80 | 7.110 |
| `Lens3` | Collimate the narrowed beam before the target | 700 | 360 | 5.693 |
| `Lens4` | Expand the post-target beam toward `Lens5` | 650 | 95 | 10.287 |
| `Lens5` | Collimate the expanded beam and form the image at the detector | 5200 | 350 | 1.862 |

Each iron ring surrounds a vacuum bore named `Lens1Bore` through `Lens5Bore`. A local field manager applies the prescribed field inside that bore. The paraxial design sets the nominal magnification, and magnetic rotation and residual divergence appear in the tracked beam.

---

## F-shaped and image targets

<img src="docs/coordinate_shape.png" alt="Polygon coordinates for the F-shaped target" width="300">

The original target uses an F-shaped pattern made of tungsten (`G4_W`). The tungsten blocks the electron beam through the pattern, leaving a clear silhouette on the detector.

The image target uses [`speaki-3.png`](docs/speaki-3.png) with a pixel pitch of 0.32 mm. Fully transparent pixels use `G4_Galactic` (level 0). For the other pixels, alpha times darkness selects one of ten levels. The levels use air, lithium hydride, adipose tissue (`flesh`), sucrose (`sugar`), carbon, PTFE, silicon dioxide, silicon, titanium, and tungsten in that order. All tiles, including vacuum tiles, share a thickness of 0.75 µm. The material order follows the measured detector signal at 200 keV. [Geant4 material database](https://geant4.web.cern.ch/documentation/dev/bfad_html/ForApplicationDevelopers/Appendix/materialNames.html)

- To generate a pattern from a different PNG, change the file path passed to `BuildPNGTarget()` in the PNG target block. [DetectorConstruction.cc](src/DetectorConstruction.cc)

The detector contrast comes from electron transport through the materials and energy deposited in the silicon. The offscreen macro renders the image-target result in grayscale, and the projected image can rotate with the magnetic optics. In the geometry viewer, all tiles, including the `G4_Galactic` tiles for transparent pixels, form a solid red square. [Image target detector result](docs/speaki_detector.png)

In `DetectorConstruction.cc`, leave one complete target block active and wrap the other two in `/* ... */`, then rebuild. Both image blocks use the pixel pitch, common tile thickness, and material table directly above them. [DetectorConstruction.cc](src/DetectorConstruction.cc)

| Target block | Specimen |
|---|---|
| Method 1 – original tungsten F | Builds the original outline as a 5 mm thick tungsten specimen. |
| Method 2 – PNG | Converts [`pump-1.png`](docs/pump-1.png) to material indices at startup. |
| Method 3 – saved matrix | Reads [`speaki-3.matrix`](docs/speaki-3.matrix) at startup. The first line gives width and height, followed by 100 rows of indices from `0` to `10`. |

---

## Build and run

The application uses a C++17-capable compiler, CMake 3.16 or later, libpng 1.6 or later, and a Geant4 installation with its physics datasets. The build and batch macros were verified with Geant4 11.4.2. Make Geant4 available in your shell or set `Geant4_DIR` to the directory containing `Geant4Config.cmake`. [Geant4 installation guide](https://geant4.web.cern.ch/documentation/dev/ig_html/InstallationGuide/) · [CMake integration](https://geant4.web.cern.ch/documentation/dev/ig_html/InstallationGuide/buildtools.html)

From the repository root on Linux or macOS, with Geant4 configured in the shell, run

```sh
mkdir build
cd build
cmake ../build
make
./example
```

CMake copies the macros and both image target inputs into the build directory. `run.mac` runs 1,000 events and requests two Geant4 worker threads. The `-DWITH_GEANT4_UIVIS=OFF` configure option lets a batch-only build omit the UI and visualization component requests.

| Command from `build/` | Result |
| --- | --- |
| `./example run.mac` | Writes the `target` and `detector` ntuples to `results.root`. |
| `./example init_invis.mac` | Checks overlaps and saves `detector.csv` and `speaki_detector.png` after 850,000 events with either image target. With the original F target it runs 250,000 events and saves `F_detector.png`. PNG export uses Geant4's `TSG_OFFSCREEN` driver. |
| `./example` | Starts the interactive UI and loads `init_vis.mac` and `vis.mac`. The supplied visualization macro opens an OpenGL viewer. |

In the interactive session, run `/tracking/storeTrajectory 1` followed by `/run/beamOn 20` to display trajectories. The batch modes write into the working directory and use the same name, `results.root`.

Each ntuple row describes a track entering the target or detector at a geometry boundary. It includes the event ID, volume, transverse coordinates in mm, angles in radians, kinetic energy in MeV, particle name, track ID, and parent ID. The CSV and PNG show energy deposited in a `250 × 250 × 1` scoring mesh aligned with the silicon detector. The default transverse bin width is 2 mm.

---

## Change the design

Edit `DesignColumn()` to set each lens's effective focal length, bore half-length, iron ring dimensions, minimum bore radius, and optional F-number. The same function sets the electron energy, target illumination radius, clearances, and projection magnification. `Lens5` takes its focal length from `Lens4` and the specified magnification. Rebuild after changing these values. The program prints the resulting lens positions, fields, bore radii, and principal-plane offsets at startup. [DetectorConstruction.cc](src/DetectorConstruction.cc)

An unset F-number (`std::nullopt`) lets the traced beam envelope determine the bore radius, subject to the specified minimum. With an F-number of 3.5, for instance, `Lens2` uses a bore radius of about 221.4 mm at its default 1550 mm focal length. The design checks focal length and aperture feasibility, element clearances, and whether the projected beam fits on the detector. Invalid designs report an error before Geant4 starts.

---

## Source files and functions

```mermaid
flowchart TD
    Main["example.cc"] -->|configures the geometry| DC["DetectorConstruction.cc"]
    Main -->|configures user actions| AI["ActionInitialization.cc"]
    DC -->|converts optical designs to magnetic lens parameters| TO["TEMOptics.cc"]
    DC -->|uses lens field profiles| ML["MagneticLens.cc"]
    AI --> PG["PrimaryGeneratorAction.cc"]
    AI --> ST["SteppingAction.cc"]
    AI --> RA["RunAction.cc"]
    PG -->|reads source parameters| DC
    ST -->|adds boundary rows| AN["G4AnalysisManager"]
    RA -->|handles recorded data| AN
```

---

| Source | Functions and responsibilities |
| --- | --- |
| [example.cc](example.cc) | `main()` validates the cached design, registers the detector and actions, selects the `FTFP_BERT` physics list, and launches a macro or the interactive UI. |
| [DetectorConstruction.cc](src/DetectorConstruction.cc) | `DesignColumn()` fits the lenses, computes positions, traces the edge ray, sizes bores, and validates the layout. `GetColumn()` caches the resulting `Column` for geometry, field setup, and `GetSourceParameters()`. |
| [DetectorConstruction.cc](src/DetectorConstruction.cc) | `Construct()` builds the geometry and sets detector aliases for scoring. `PrintLensOptics()` reports each fitted lens. `ConstructSDandField()` calls `AttachLensField()` to register a `MagneticLens` with the bore's `G4FieldManager`. |
| [TEMOptics.cc](src/TEMOptics.cc) | `CalculateMagneticField()` returns the field strength, Gaussian width, and principal-plane offset. Internally, `MagneticRigidity()` computes the magnetic rigidity, `TraceGaussian()` integrates a paraxial ray, and `ParallelRayResponse()` extracts the matrix response to a parallel input ray. |
| [TEMOptics.cc](src/TEMOptics.cc) | `TraceLens()` returns the exit ray and its largest sampled radial excursion in the bore. `CalculateBoreRadius()` uses that excursion to compute or validate the aperture. |
| [MagneticLens.cc](src/MagneticLens.cc) | The constructor stores `B0`, `sigma`, and the center position. Geant4 calls `GetFieldValue()` during tracking to evaluate the field at a point. |
| [ImageTarget.cc](src/ImageTarget.cc) | `BuildPNGTarget()` converts PNG pixels to material numbers. `BuildMatrixTarget()` reads saved numbers from a file. Both use the same builder to place square tiles, with one reusable tile volume per material. |
| [ActionInitialization.cc](src/ActionInitialization.cc) | `Build()` registers primary generation, stepping, and run actions. `BuildForMaster()` registers the master run action for multithreaded execution. |
| [PrimaryGeneratorAction.cc](src/PrimaryGeneratorAction.cc) | The constructor configures the General Particle Source with the column's default point, cone, and energy. `GeneratePrimaries()` creates the event's primary vertex. |
| [SteppingAction.cc](src/SteppingAction.cc) | `UserSteppingAction()` records boundary entries into `Target` and `Detector` through `G4AnalysisManager`. |
| [RunAction.cc](src/RunAction.cc) | The constructor defines the ntuple schema. `BeginOfRunAction()` opens the ROOT output, and `EndOfRunAction()` writes and closes it. |

---

## Field and ray equations

### Gaussian bore field

Let $L$ be a bore's axial half-length, $U=L/\sigma$ the dimensionless cutoff, and $z_c$ the lens center. The default cutoff is $U=4.5$, so the axial field is evaluated over $z_c\pm L$ with $\sigma=L/U$.

$$
B_z(z)=B_0\exp\left[-\frac{(z-z_c)^2}{2\sigma^2}\right],\qquad
B_r(r_\perp,z)=-\frac{r_\perp}{2}\frac{dB_z}{dz}
$$

The radial fringe term follows from $\nabla\cdot\mathbf{B}=0$ to first order in the distance from the axis, $r_\perp=\sqrt{x^2+y^2}$. In Cartesian coordinates the code uses $B_x=x(z-z_c)B_z/(2\sigma^2)$ and $B_y=y(z-z_c)B_z/(2\sigma^2)$. [Nash, *Solenoid Fringe Optics*, SLAC–AP–136, §1](https://inspirehep.net/files/26dd27efcdae7e4fc724569146ce4b52)

### Effective focal length and field strength

For electron kinetic energy $K$, $pc=\sqrt{K(K+2m_ec^2)}$ and the magnetic rigidity is $B\rho=p/\lvert q\rvert$. Let $s$ increase along the beam, and let $r$ be a signed transverse coordinate in the Larmor frame. With $u=(s-s_c)/\sigma$, the paraxial equation becomes

$$
\frac{d^2r}{ds^2}+\left(\frac{B_z}{2B\rho}\right)^2r=0
\quad\Longrightarrow\quad
\frac{d^2r}{du^2}+k^2e^{-u^2}r=0,\qquad
k=\frac{B_0\sigma}{2B\rho}.
$$

The fourth-order Runge–Kutta (RK4) integrator advances the ray from $-U$ to $+U$. For a parallel input ray of height $r_0$, the exit height and slope supply two entries of the ray transfer matrix $M$.

$$
A=\frac{r_{\mathrm{out}}}{r_0},\qquad
C=\frac{(dr/ds)_{\mathrm{out}}}{r_0},\qquad
f=-\frac{1}{C}.
$$

The solver locates the first maximum of focusing power $-C$, then uses bisection between zero field and that maximum to match $C=-1/f$. It converts the resulting $k$ to $B_0=2B\rho k/\sigma$. The symmetric field is equivalent to a thin-lens matrix with a drift $h=f(1-A)$ on each side. The principal-plane offset is $\Delta=L-h$, so the front and rear planes lie at $z_c+\Delta$ and $z_c-\Delta$, respectively. [Khan and Jagannathan, round magnetic electron lenses, §§4–6](https://arxiv.org/abs/2009.13943) · [Wandell, effective and back focal lengths](https://wandell.github.io/FISE-git/chapters/optics-06-morelenses.html#effective-and-back-focal-lengths)

For a weak lens, taking the ray height as nearly constant through the field gives the approximation

$$
\frac{1}{f} \approx \frac{B_0^2 \sigma \sqrt{\pi} \mathrm{erf}(U)}{4(B\rho)^2}.
$$

The fitted values use the integrated ray, whose height can vary inside the bore. [Derivation in TEMOptics.cc](src/TEMOptics.cc)

### Column imaging and aperture

`Lens2` and `Lens3` share a focus and reduce the collimated illumination radius by $f_3/f_2$. `Lens4` and `Lens5` share a focus with projection magnification magnitude $m=f_5/f_4$. For target and detector distances $a$ and $b$ measured from the appropriate principal planes, the layout sets the matrix entry $M_{12}$ to zero so that the ray's position at the detector is independent of its input slope in the paraxial model.

$$
M_{12}=f_4+f_5-ma-\frac{b}{m}=0.
$$

With an explicit F-number $N=f/D$ and bore diameter $D$, the bore radius is $R=f/(2N)$. Automatic sizing uses $R=\max(R_{\min},\,1.2R_{\mathrm{beam}}+5\,\mathrm{mm})$, where $R_{\mathrm{beam}}$ is the maximum sampled radius of the edge ray in that bore. [Layout code](src/DetectorConstruction.cc) · [Optics calculation](src/TEMOptics.cc)

---

## Credits

- The application follows the code structure of the `examplekorea` project from the 13th International Geant4 Tutorial in Korea (November 30–December 4, 2026). [Tutorial example repository](https://github.com/asytov00/examplekorea)
- Codex helped refine the code comments and simplify the code.
- The sample target image uses artwork from EPIDGames Inc.'s *Trickcal re:vive*. [`speaki-3.png`](docs/speaki-3.png)

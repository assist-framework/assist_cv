# OpenCVLiverMarkerTracker — archived prototype (2026-10-13)

## Purpose of the historical experiment

The original component was intended to track manually initialized liver / radiographic marker positions between image frames. It attempts to build marker templates from an inverted Scharr-gradient image, track local features with pyramidal Lucas–Kanade optical flow, and also contains experimental ORB / template-matching utilities. Some generated images were intended for debug/visualization, alongside marker-count and detected-position outputs.

The concept is meaningful, but the source is **not a functioning Assist component** and should not be enabled or renamed into a production factory registration in its current form.

## Source-confirmed reasons for deprecation

1. Both the original header and CPP registration were completely enclosed by `#ifdef NOINPUT`; the component was inactive in normal builds.
2. `BaseOpenCVTracker` requires pure virtual `execute()` with no arguments, but this class defines `execute(core::TaskEvent*)` and `tracking(core::TaskEvent*)`. Removing `NOINPUT` does **not** produce a concrete compatible factory node.
3. `tracking()` loops from `j=3` to `j<4`, so it unconditionally indexes only the fourth manual marker and can access past the end for fewer than four markers. The similarly named `execute(core::TaskEvent*)` loops from 4 to 4 and never processes a marker.
4. The optical-flow helper `NMultipleMatching` never adds points to its `List_Matches` output; the active tracking path therefore clears detected markers but cannot report successful matching positions from that helper.
5. `templateExtractor` checks bounds against `m_template_size` but constructs an ROI of `2*m_template_size` in both dimensions. Near image edges this can throw an OpenCV out-of-bounds exception.
6. Legacy `installTask` / link registration style and commented scheduler wiring suggest further Assist API migration work; compilation and scene operation were never demonstrated.
7. A distinct registered `OpenCVOpticalFlowTracker` already provides the general Lucas–Kanade point-tracking operation; it is not a drop-in replacement for the experimental radiographic template logic.

## Preservation / future revival

- The original `.h` and `.cpp` are moved here **unchanged**, including their disable guards; this directory is outside the active `assist_cv/src/` GLOB and excluded from plugin compilation.
- No other component and no `.flow` in the directly inspected `assist_cv` scene folders referenced this exact class. This is **not** a repository-wide usage guarantee.
- If a liver-specific tracker is still required, implement and name a new native component after defining its intended marker inputs, per-marker status/output and frame/update contracts. Prefer to reuse existing `OpenCVOpticalFlowTracker` for LK tracking and validated image-filter dataflow for preprocessing, rather than enabling this exact prototype.
- Historical source is retained for algorithm archaeology, not as supported or buildable code.

**Verification:** source code, parent abstract interface, native optical-flow counterpart, plugin CMake GLOB and three plugin-local `.flow` files inspected on 2026-10-13. No native build/runtime test.

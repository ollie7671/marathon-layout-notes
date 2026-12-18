# Animation lifetime reference model

An independently authored C++17 conceptual experiment. This is **not Tiger Engine or Marathon code** and contains no game-derived data, offsets, encoding or structures.

- [model.hpp](model.hpp): registry, shared definition, continuity, immutable poses, lease-based storage, producing job, and two owner policies.
- [tests.cpp](tests.cpp): three deterministic experiments for each architecture; checks stay active in Release builds.
- [test-results.txt](test-results.txt): recorded application output from the six passing CTest cases.
- [Report 16](../../docs/16-animation-lifetime-reference-model.md): ownership guarantees, traces and limitations.

Architecture A retains the latest pose on its animation owner. Architecture B retains no completed output on that owner. Both preserve consumer leases after the producing job is destroyed.

## Build and run

Requires an existing C++17 compiler and CMake 3.16 or newer. No third-party libraries or downloads.

From the repository root on the tested Windows/MSVC toolchain:

```powershell
cmake -S examples/animation-lifetime-reference -B examples/animation-lifetime-reference/build -G "Visual Studio 17 2022" -A x64
cmake --build examples/animation-lifetime-reference/build --config Release
ctest --test-dir examples/animation-lifetime-reference/build -C Release --output-on-failure -V
```

Use an already configured developer shell or the full path to installed CMake. Other generators/compilers are not verified by this report. The executable can also run all six cases with no arguments, or one case with arguments such as A copies.

## Contract boundaries

The scheduler is a deterministic, single-threaded sequence. A consumer's finish call (or lease destruction) represents completion. Never keep a borrowed Pose reference past its lease, and do not reinterpret reference counting as a hardware completion fence. Definitions are immutable inputs. IDs are unique only within one Registry lifetime.

Pool slots are reusable after every strong reference ends, including the producer and Architecture A's current-pose reference. A failed batch releases partial allocations without changing continuity. Equal poses refer to equal semantic fields, not raw object bytes.

Only this independently authored program is compiled and executed. Build products belong in the ignored build directory; do not commit executables.

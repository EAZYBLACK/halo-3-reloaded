# Function inventory and offline execution

Use the [function map](../../port/tools/function_map.py) to choose the next case to trace. A row identifies a candidate definition by file, line and byte column. The report keeps references, [review examples](source-scopes.tsv) and measured calls separate. It never assigns a file rating to all of its functions.

## Baseline

On the source and fixtures at `d220b352`, the parser scanned 1,099 tracked C++ files under `tu/` and found **29,569 candidate definitions**. The [engine notes](README.md) point inside 680 of them. Twelve offline suites entered **419 distinct functions across 43 files**. Of those, 174 also contain a line referenced by the notes. Counts overlap. A reference may be a single call site.

| Source directory | Candidate definitions | Contain a linked line | Entered in these suites |
| --- | ---: | ---: | ---: |
| blamlibxbox | 11,122 | 264 | 120 |
| objectslibxbox | 3,200 | 150 | 238 |
| networkinglibxbox | 4,538 | 142 | 50 |
| interfacelibxbox | 3,053 | 7 | 10 |
| ailibxbox | 3,137 | 64 | 1 |
| All directories | 29,569 | 680 | 419 |

The measured set includes the ten individual [combat and vehicle suites](fixture-coverage.md), the [joined combat replay](combat-guide.md) and [co-op actor controls](actor-controls.md). The joined cases entered 168 functions. Some selected functions had zero calls in that replay and ran in a separate test. Adding their totals would count the same bodies twice. The actor cases entered ten functions and observed 122 of 182 condition outcomes reported by LLVM. These suites target specific decisions and replace much of the surrounding world. Other offline tests, game sessions and retail behaviour are outside these counts.

### Where the count is uncertain

- Tree-sitter reports syntax problems somewhere in 236 files. The inventory flags 425 candidate definitions with internal parse errors. It excludes 19 function nodes without a recognised name or compound body. Missing definitions can also leave no node at all.
- Two measured functions have syntax flags, `weapon_owner_autoaimed_on_lockable_target` and `c_havok_component::calculate_impulse`. Their complete extracted text matched the profiles and Clang compiled both. Inspect the source before using their internal syntax trees.
- Of the 1,078 [file examples](gameplay-reviews.md), one names data. The parser matched 1,076 of the remaining 1,077 function signatures. The exception is `actor_moving_compute_jump_velocity`. The example points to the Xbox signature and this scan selects the PC branch. Both signatures use the same body.
- This is a source scan. It selects the PC side of three common preprocessor guards, handles a few calling convention and inline markers, and otherwise leaves macros and alternatives unresolved. It includes inline methods defined in these files. Headers, host port files, generated output, lambdas as separate entries and runtime dispatch are outside scope. There is no reliable percentage for total engine understanding.

## Battle rifle delivery extension

The [packet-to-damage replay](br-delivery.md) at `ebe295b9` adds an optional sender profile. The baseline above remains the same 12 test suites. Combining the fresh baseline with this extra profile yields **437 distinct functions in 48 files**, including **68 in networking**. The sender entered 20 functions. Two weapon encoding functions already ran in the baseline, leaving 18 additional functions across five additional files. One selected function had no calls. The inventory's 438 profiled definitions therefore include 437 entered definitions. These counts only cover the selected functions in the supplied suites.

## Reproduce

Use Python 3.10 or later with the optional [parser dependencies](../../port/tools/function-map-requirements.txt) in an isolated environment. The existing file-level tools do not require them. From the repository root run the commands separately.

```sh
python -m pip install -r port/tools/function-map-requirements.txt
python -B port/tools/tests/test_function_map.py
python -B port/tools/function_map.py --libraries
python -B port/tools/function_map.py --functions
```

For execution evidence, add fresh UTF-8 TSV files from the [LLVM coverage tools](fixture-coverage.md). Without profiles the two execution columns have no observations. The following Python snippet runs the baseline suites one at a time and discards the intermediate reports. It requires Clang, the profiling runtime, llvm-profdata and llvm-cov.

```python
from pathlib import Path
import subprocess
import sys
import tempfile

suites = (
    "actor_controls", "vitality", "combat_decisions", "weapon_firing",
    "projectile_flight", "shot_events", "shot_credit", "death_credit",
    "slayer_scoring", "vehicle_handling", "impact_decisions", "trigger_score",
)
with tempfile.TemporaryDirectory() as directory:
    reports = []
    for name in suites:
        report = Path(directory) / (name + ".tsv")
        with report.open("wb") as output:
            subprocess.run([sys.executable, "-B", f"port/tools/tests/{name}.py", "--coverage"],
                           check=True, stdout=output)
        reports.append(report)
    subprocess.run([sys.executable, "-B", "port/tools/function_map.py",
                    "--libraries", "--profile", *reports], check=True)
```

To include the delivery extension on Windows, insert this block inside the temporary directory context just before the final map command. It reads the installed map settings.

```python
    import os
    maps = Path(os.environ["LOCALAPPDATA"]) / "halo3/disc/maps"
    report = Path(directory) / "br_delivery.tsv"
    with report.open("wb") as output:
        subprocess.run([sys.executable, "-B", "port/tools/tests/br_delivery.py", maps,
                        "--coverage"], check=True, stdout=output)
    reports.append(report)
```

Replace `--libraries` with `--functions` for a filterable TSV. Look for a relevant page in `pages`, then check `profiled` and `entered`. A profiled row with an empty `entered` column had no calls in the supplied runs. Names in `entered` identify the fixtures or joined stages that reached it. The file example flag requires a matching symbol on the active signature. Columns use the original source coordinates. A link on a line shared by multiple definitions can count for more than one.

The [profile writer](../../port/tools/tests/fixture_coverage.py) fingerprints the actual extracted text. The join requires path, start line, symbol and an exact SHA-256 match including the original conditional branches, with line endings normalised to LF. A changed function, shifted line or unmatched profile fails the command. Discard partial TSV output on failure. Regenerate reports after changing the source, fixture or its dependencies. A body match cannot detect a changed header, compiler option or test stand-in.

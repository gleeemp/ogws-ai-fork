# ogws

[![Build Status]][actions] [![Code Progress]][progress] [![Data Progress]][progress] [![Discord Badge]][discord]

[Build Status]: https://github.com/doldecomp/ogws/actions/workflows/build.yml/badge.svg
[actions]: https://github.com/doldecomp/ogws/actions/workflows/build.yml
[Code Progress]: docs/progress/code.svg
[Data Progress]: docs/progress/data.svg
[progress]: docs/fork-notes.md#progress
[Discord Badge]: https://img.shields.io/discord/727908905392275526?color=%237289DA&logo=discord&logoColor=%23FFFFFF
[discord]: https://discord.gg/hKx3FJJgrV

<!-- markdownlint-disable MD033 -->
[<img src="docs/progress/units.svg" width="512" height="256" alt="Units by code size: green fully matched, blue partly matched, grey not started">][progress]
<!-- markdownlint-enable MD033 -->

Work in progress: this matching decompilation is not complete.

ogws rebuilds the retail executable of the sports title from reconstructed C and C++ source. Each function is
written so that the original compiler produces the same machine code as the retail game. This repository is an
AI-assisted fork of [doldecomp/ogws](https://github.com/doldecomp/ogws). Most added code was written by AI coding
agents and checked by the build, not reviewed line by line by a human. The fork is published as a reference for the
upstream project, and nothing here is offered upstream as a pull request.
[docs/fork-notes.md](docs/fork-notes.md) has the progress, the method and the findings.

## Progress compared with upstream

A snapshot from 2026-12-24: 84.74% of code matched, 52.67% of code linked, and 13,696 of 14,122 functions matched.
The figure under the code rules is lower, because some matched functions still use forms the project rules do not
accept.

Some functions are assembly, because the original was: special registers, cache and exception handling, the debugger
monitor and the paired-single maths. [docs/assembly.md](docs/assembly.md) names every one of them and marks those this
fork added. All other source is C and C++.

**A further 1.68% of code (101 functions) is equivalent but not matching**: its C behaves like retail but does not
compile to the same bytes. It is in [equiv/](equiv/README.md), is not linked into the build and is not counted in
the figures above.

Both maps use upstream's units in the same layout, so each rectangle is the same code in both: left is upstream
as reported by [decomp.dev](https://decomp.dev/doldecomp/ogws), right is this fork's functions at the same
addresses (green when every function in the unit matches).

<!-- markdownlint-disable MD033 -->
| Upstream | This fork |
| --- | --- |
| <img src="docs/progress/upstream-units.svg" width="400" alt="Upstream progress by unit"> | <img src="docs/progress/fork-on-upstream-units.svg" width="400" alt="This fork's progress on upstream's units"> |

<img src="docs/progress/compare.svg" width="720" alt="Bar chart: upstream and this fork, overall and by category">
<!-- markdownlint-enable MD033 -->

The current table, the per-category numbers and the definitions are in
[docs/fork-notes.md](docs/fork-notes.md#progress).

[Start playing](#start-playing) | [Build](#development) | [Progress](#progress-compared-with-upstream) | [Docs](docs/README.md)

## Contents

- [Progress compared with upstream](#progress-compared-with-upstream)
- [Start playing](#start-playing)
- [What you get](#what-you-get)
- [Usage](#usage)
- [AI and LLM policy](#ai-and-llm-policy)
- [Files and folders](#files-and-folders)
- [Reporting a problem](#reporting-a-problem)
- [Development](#development)
- [Credits and licence](#credits-and-licence)

## Start playing

Requirements:

- A retail disc image of the sports title. US revision 1 (`RSPE01_01`) is the default. US revision 0 (`RSPE01_00`)
  is also supported.
- Python 3 and ninja.
- Windows, Linux or macOS. On Linux and macOS the build downloads wibo, a wrapper for the original Windows
  compilers, and uses it automatically. On Windows, use native tools.

Steps:

1. Clone this repository and enter its folder:

   ```sh
   cd ogws
   ```

2. Find the version of your disc. On the title screen, press this combination on any remote:
   `A, D-Up, 2, D-Down, B, 1, 1, B, D-Left, A, D-Right`.
   The build date shows in a corner of the screen.

   | Build date | Version         | ID          |
   | ---------- | --------------- | ----------- |
   | 2006/10/07 | US (Revision 0) | `RSPE01_00` |
   | 2007/07/05 | US (Revision 1) | `RSPE01_01` |

3. Copy the disc image into the folder for its version, for example `orig/RSPE01_01/`. The supported formats are
   ISO (GCM), RVZ, WIA, WBFS, CISO, NFS, GCZ and TGC. You can delete the image after the first build.

4. Configure the build:

   ```sh
   python3 configure.py
   ```

   To build the other version, add `--version RSPE01_00`.

5. Build:

   ```sh
   ninja
   ```

   A good build ends with `build/RSPE01_01/main.dol: OK`. This means the rebuilt executable is byte for byte
   identical to the retail one. The original executable of US revision 1 has SHA-1
   `8bb422971b88b5551a37de98db69557df7b46637`.

Per-system tool install steps are in [docs/getting_started.md](docs/getting_started.md).

## What you get

- C and C++ source that rebuilds the retail executable byte for byte.
- A progress report per unit and per function.
- Notes on the fork's method, findings and credits for work taken from other projects.
- A list of [every function that uses assembly](docs/assembly.md).

## Usage

### Check progress

```sh
python3 configure.py progress
```

The command prints each unit with its matched and linked percentages, function counts and data bytes. After a
build, `ninja progress` does the same. The full snapshot is in
[docs/fork-notes.md](docs/fork-notes.md#progress).

### Diff a function

After the first build, `objdiff.json` exists in the project root. Download objdiff from
[encounter/objdiff](https://github.com/encounter/objdiff), set the project directory to this repository and select an
object in the left sidebar. objdiff rebuilds when source files, headers, `configure.py`, `splits.txt` or
`symbols.txt` change. More detail is in [docs/getting_started.md](docs/getting_started.md).

### Build options

- `python3 configure.py --version RSPE01_00` builds the other supported version.
- `python3 configure.py --non-matching` builds equivalent but non-matching objects.
- `python3 configure.py --map` writes map files.
- `python3 configure.py --help` lists every option.

## AI and LLM policy

The upstream project accepts LLM-written code for the game code only, with restrictions, and does not accept
LLM-written SDK code. This fork's added code is AI-generated. Upstream decides for itself what it can use. Read the
full policy in the upstream project and the method in [docs/fork-notes.md](docs/fork-notes.md).

## Files and folders

| Path                | What is there                                                                        |
| ------------------- | ------------------------------------------------------------------------------------ |
| `src/`              | Reconstructed C and C++ source, one folder per library                               |
| `include/`          | Headers that match the source                                                        |
| `config/RSPE01_01/` | `splits.txt`, `symbols.txt`, `config.yml` and `build.sha1` for the version            |
| `orig/RSPE01_01/`   | Your disc image and the extracted original files (ignored by git)                    |
| `build/`            | Build output and `report.json` (ignored by git)                                      |
| `docs/`             | Guides and reference, indexed in [docs/README.md](docs/README.md)                    |
| `tools/`            | Build helper scripts                                                                |
| `configure.py`      | Generates `build.ninja` and `objdiff.json`                                            |

## Reporting a problem

A report needs:

- the commit or branch,
- the game version (`RSPE01_01` or `RSPE01_00`),
- the command you ran and its full output,
- what you expected and what happened.

Open an issue where you found this repository. A problem that also exists in the base project can go to the
[upstream tracker](https://github.com/doldecomp/ogws/issues). Never attach the game's files or a disc image.

## Development

Build and check:

```sh
python3 configure.py
ninja
ninja progress
```

- A build must end with `main.dol: OK`. The verifier compares the rebuilt executable with
  `config/RSPE01_01/build.sha1`.
- For one unit, compile it and diff a single symbol with `build/tools/objdiff-cli`. This takes seconds instead of
  the minutes of a full build.
- The rules for agents are in [AGENTS.md](AGENTS.md). The code and comment style is in
  [docs/contributing.md](docs/contributing.md). [docs/README.md](docs/README.md) indexes the documentation.

## Credits and licence

- This project is a fork of [doldecomp/ogws](https://github.com/doldecomp/ogws). The upstream project builds on
  [dtk-template](https://github.com/encounter/dtk-template) and [decomp-toolkit](https://github.com/encounter/decomp-toolkit) by encounter.
- Several functions come from other public forks and decompilations. [docs/fork-notes.md](docs/fork-notes.md)
  credits each one.
- Licence: [CC0 1.0](LICENSE). The game and its assets belong to their owners. This project is not affiliated with
  Nintendo.

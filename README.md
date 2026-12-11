# My CP Notebook

This is my personal notebook for competitive programming. I keep here all the
problems that I solve, my library of algorithms and the contests where I
participate. I write this README mostly for me, so I don't forget how I
organized everything and how to use my script.

## How the repo is organized

```
library/      my reusable code (algorithms and data structures)
problems/     practice problems, one folder for each judge
contests/     real contests and simulations (with PDFs and notes)
cpn.sh        my helper script
LOG.md        my daily log (the script creates it, I don't edit it by hand)
pruebas/      trash code for testing things (it is ignored by git)
```

### library/

- `plantilla.cpp` is my template. `cpn new` copies it for every new problem.
- `cheatsheet.tex` / `cheatsheet.pdf` is my cheatsheet for contests.
- Topics: `ds/` (sparse table, monotonic stack), `graphs/` (traversals),
  `math/` (sieve, SPF, factorization, modular power), `misc/`.
- `dp/` and `strings/` are still empty. I need to fill them.
- Files in library don't have the header (Problema / Estado / Tags).

### problems/

One folder for each judge: `codeforces`, `atcoder`, `cses`, `uva`, `spoj`,
`omegaup`, `leetcode`, `usaco`, `coci`.

### contests/

- `icpc/` → `mx/2026/` (2da fecha, repechaje) and `latam/2025/`
- `codingcup/` → `2025/`, `2026/` (with the statements in `problemas/`) and `practica/`
- `cpc/` → the practices of the club (`p6/`, `p11/` and some loose problems)
- `simulaciones/` → for example `codefem-2026/` (it has my `notas.md`)

## Naming rules (I must follow them!)

- Everything in lowercase, words separated with `-`, no accents, no spaces.
- If the judge has an ID, the name starts with the ID:
  - Codeforces: `problems/codeforces/<contest>/<letter>.cpp` → `codeforces/580/a.cpp`
  - AtCoder: `problems/atcoder/<contest>/<letter>.cpp` → `atcoder/abc438/a.cpp`
  - CSES: `problems/cses/<id>-<name>.cpp` → `cses/1633-dice-combinations.cpp`
  - UVa: `problems/uva/<id>-<name>.cpp` → `uva/10020-minimal-coverage.cpp`
  - LeetCode: `problems/leetcode/<id>-<name>.cpp` → `leetcode/84-largest-rectangle-in-histogram.cpp`
  - SPOJ: `problems/spoj/<code>-<name>.cpp` → `spoj/divsum-divisor-summation.cpp`
- If I don't know the ID, I just use the name in kebab-case.
- In contests, each problem is only its letter: `a.cpp`, `b.cpp`...
- Notes are always in Markdown (`notas.md`), not `.txt`.

## The header

Every solution in `problems/` and `contests/` starts like this:

```cpp
// Problema: https://codeforces.com/contest/1062/problem/A
// Estado: AC
// Tags: implementation, math
```

- **Estado** can be `AC`, `WA`, `TLE`, `MLE`, `RE`, `CE` or `WIP`.
  When I don't finish a problem, I leave it in `WIP`. Don't lie with `AC`!
- **Tags** are in English, like the tags of Codeforces (`dp`, `greedy`,
  `binary search`, `graphs`, `bitmasks`...).

The script reads this header, so it is important to keep it updated.

## How to use cpn.sh

`./cpn.sh help` shows all of this. I don't need to write the full path anymore,
the script builds the path and the URL for me:

```bash
./cpn.sh new cf 2050a "greedy"              # problems/codeforces/2050/a.cpp
./cpn.sh new ac abc438a                     # problems/atcoder/abc438/a.cpp
./cpn.sh new cses 1633 dice-combinations    # problems/cses/1633-dice-combinations.cpp
./cpn.sh new uva 10020 minimal-coverage     # problems/uva/10020-minimal-coverage.cpp
./cpn.sh new lc 84 largest-rectangle-in-histogram
./cpn.sh new spoj divsum divisor-summation  # problems/spoj/divsum-divisor-summation.cpp
./cpn.sh new omegaup "Linda y sus libros"   # problems/omegaup/linda-y-sus-libros.cpp (no URL)
./cpn.sh new https://codeforces.com/contest/2050/problem/A   # also works with the URL (CF and AtCoder)
./cpn.sh new contest icpc/mx/2027/1ra a b c d e              # one file for each letter
./cpn.sh new problems/whatever/x.cpp <url> <tags>            # the long way still works

./cpn.sh ac              # change Estado WIP -> AC of the last WIP file I edited
./cpn.sh ac <file>       # or of one file in specific
./cpn.sh ac -c [file]    # AC + commit + push (all in one, faster)
./cpn.sh save [-n]       # write LOG.md, commit and push (auto) for each problem
                         # -n: simulation mode (shows what it would do)
./cpn.sh hoy             # show what I did today
./cpn.sh stats           # count of problems for each state
```

The names are converted to kebab-case automatically ("Dice Combinations" →
`dice-combinations`), but accents are not removed, so I write them without accents.

### Shortcut so I only write `cpn`

- Git Bash: add this line to `~/.bashrc`
  ```bash
  alias cpn='~/Documents/cp-notebook/cpn.sh'
  ```
- PowerShell: add this to my profile (`notepad $PROFILE`)
  ```powershell
  function cpn { bash ~/Documents/cp-notebook/cpn.sh @args }
  ```

The script always works from the root of the repo, so I can call it from any folder.

**On Windows?** See [SETUP-WINDOWS.md](SETUP-WINDOWS.md) for:
- Fast Git credential caching (no more login prompts)
- PowerShell alias for `cpn` command
- Disabling slow VS Code Server downloads

### My normal workflow (optimized)

**Fast path (most of the time):**
1. Create: `cpn new cf 2050a` (starts with `Estado: WIP`, opens in VS Code)
2. Solve it
3. Mark as AC: `cpn ac -c` (AC + commit + push all in one)

**Or slower path (if you want to check first):**
1. Create: `cpn new cf 2050a`
2. Solve it. When I get AC: `cpn ac`
3. Save everything:
   ```bash
   ./cpn.sh save -n   # first check what it will do
   ./cpn.sh save      # then do it (auto-push now)
   ```
4. At the end of the day, `./cpn.sh hoy` to see my progress.

### Things to remember

- `save -n` doesn't change anything, it only shows. Use it first always.
- `stats` counts from `LOG.md`, not from the headers. So if I change a header,
  `stats` only sees it after the next `save`.
- `save` makes one commit **for each file**. For big changes (move folders,
  rename a lot of files) it is better to make one normal `git commit` by hand.
- `save` now auto-pushes by default (removed the need for `-p`). It's faster.
- `save` is fast: it reads headers with pure bash. The slow part is git commits.
- `cpn.sh` must have LF line endings. The `.gitattributes` already forces this.
- **Git Credential Caching**: First time you push, you'll be asked for credentials.
  After that, Git Credential Manager will cache them (no login every time).
  If you're still getting login prompts, run:
  ```bash
  git config --global credential.helper manager-core
  ```

## What git ignores

Look at `.gitignore`. Basically: compiled binaries, `.exe`, the test cases of
CompetiTest/CPH (`*_input0.txt`, `.cph/`), editor files, LaTeX garbage
(`.aux`, `.toc`...) and the `pruebas/` folder.

## TODO (things that I still need to do)

- [ ] Find the IDs of these problems:
  - `problems/codeforces/xd.cpp`
  - `problems/codeforces/a.cpp` (it is only the template, maybe I delete it)
  - `problems/atcoder/sinnombre.cpp`
  - `problems/uva/demanding-dilemma.cpp` (I think it is 11550)
  - `problems/uva/distributing-ballot-boxes.cpp` (I think it is 12390)
  - `problems/spoj/counting-divisors.cpp`
  - `problems/usaco/maximum-distance.cpp`
  - `problems/omegaup/`: `esta-linea-no-tiene-fin`, `fulanito`,
    `inventario-de-minecraft`, `periodo-pisano`
- [ ] Finish the problems in `WIP`:
  - `problems/cses/1637-removing-digits.cpp`: the code is pasted two times, delete the second copy
  - `problems/codeforces/151/c.cpp`: only the beginning, it doesn't compile
  - `contests/cpc/t-shirt-buying.cpp`: incomplete, it doesn't compile
  - `problems/leetcode/503-next-greater-element-ii.cpp`: only reads the input
  - `contests/simulaciones/codefem-2026/c.cpp`: only comments ("it is DP")
  - `contests/cpc/strip.cpp` and `contests/cpc/goblins.cpp`: remove the debug prints
- [ ] Put code in `library/dp/` and `library/strings/`.
- [ ] Move good code from my solutions to `library/` (for example the 0-1 BFS,
      the Fenwick tree of codefem, the monotonic stack).

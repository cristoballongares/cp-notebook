# Competitive Programming Notebook

Mi colección personal de soluciones de programación competitiva: biblioteca de
algoritmos reutilizables, práctica por juez y concursos/simulacros.

## Estructura

```
library/                 Algoritmos y estructuras de datos reutilizables
├── plantilla.cpp        Plantilla base para cada solución (la usa cpn new)
├── cheatsheet.tex/.pdf  Hoja de referencia para concursos
├── ds/                  Estructuras de datos (sparse table, pila monótona, ...)
├── graphs/              Grafos (recorridos, ...)
├── math/                Teoría de números (criba, SPF, exponenciación modular, ...)
├── dp/                  Programación dinámica
├── strings/             Cadenas
└── misc/                Lo que no encaja en otra categoría

problems/<juez>/         Práctica suelta, una carpeta por juez
├── codeforces/  atcoder/  cses/  uva/  spoj/
└── omegaup/  leetcode/  usaco/  coci/

contests/                Concursos y simulacros (soluciones, PDFs y notas)
├── icpc/                p. ej. icpc/mx/2026/2da/, icpc/latam/2025/
├── codingcup/           p. ej. codingcup/2026/problemas/*.pdf
├── cpc/                 Prácticas del club (p6/, p11/, ...)
└── simulaciones/        p. ej. simulaciones/codefem-2026/

cpn.sh                   Script de ayuda (ver abajo)
LOG.md                   Registro diario, generado por cpn save
```

## Convenciones de nombres

- Todo en **minúsculas**, palabras separadas por **guiones**, sin acentos ni espacios.
- Si el juez tiene ID, el nombre **empieza con él**:

  | Juez       | Formato                            | Ejemplo                                      |
  |------------|------------------------------------|----------------------------------------------|
  | Codeforces | `codeforces/<contest>/<letra>.cpp` | `problems/codeforces/580/a.cpp`              |
  | AtCoder    | `atcoder/<concurso>/<letra>.cpp`   | `problems/atcoder/abc438/a.cpp`              |
  | CSES       | `cses/<id>-<nombre>.cpp`           | `problems/cses/1633-dice-combinations.cpp`   |
  | UVa        | `uva/<id>-<nombre>.cpp`            | `problems/uva/10020-minimal-coverage.cpp`    |
  | LeetCode   | `leetcode/<id>-<nombre>.cpp`       | `problems/leetcode/84-largest-rectangle-in-histogram.cpp` |
  | SPOJ       | `spoj/<código>-<nombre>.cpp`       | `problems/spoj/divsum-divisor-summation.cpp` |

- Si no se conoce el ID, se usa solo el nombre en kebab-case.
- Una segunda versión del mismo problema lleva el sufijo `-v2`.
- En concursos, cada problema se nombra con su letra (`a.cpp`, `b.cpp`, ...).
- Las notas van en Markdown (`notas.md`).

### Encabezado de cada solución

Todo `.cpp` de `problems/` y `contests/` empieza así (los de `library/` no):

```cpp
// Problema: https://codeforces.com/contest/1062/problem/A
// Estado: AC          (AC | WA | TLE | MLE | RE | CE | WIP)
// Tags: dp, greedy
```

`cpn save` lee estos campos para generar `LOG.md` y los mensajes de commit.

## cpn.sh

```bash
./cpn.sh new <ruta> [url] [tags]   # crea un problema desde library/plantilla.cpp
./cpn.sh save [-p] [-n]            # registra en LOG.md y hace un commit por problema
./cpn.sh hoy                       # muestra lo registrado hoy
./cpn.sh stats                     # total de problemas por estado
```

- **new**: crea el archivo con el encabezado (estado inicial `WIP`) y la
  plantilla. Si no se da extensión, usa `.cpp`. No sobrescribe archivos existentes.

  ```bash
  ./cpn.sh new problems/codeforces/2050/a https://codeforces.com/contest/2050/problem/A "math, greedy"
  ```

- **save**: recorre los cambios pendientes; por cada solución agrega una línea
  a `LOG.md` y hace un commit con su estado. Lo que no es solución (PDFs,
  notas, etc.) va en un solo commit de apoyo. Ignora `library/` y `pruebas/`.
  - `-n` simulación: muestra lo que haría sin modificar nada.
  - `-p` hace `git push` al terminar.
- **hoy**: imprime la sección de hoy de `LOG.md`.
- **stats**: días con actividad y conteo de registros por estado.

## Qué no se versiona

Ver `.gitignore`: binarios compilados, casos de prueba autogenerados
(CompetiTest / CPH), archivos de editor, artefactos de LaTeX y la carpeta
`pruebas/` para código desechable.

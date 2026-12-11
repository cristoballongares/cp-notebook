#!/usr/bin/env bash
# ============================================================
#  cpn - ayudante para el cp-notebook   (ver: cpn help)
#
#  Cada solución lleva un encabezado como este (cpn new lo crea solo):
#     // Problema: https://codeforces.com/contest/1062/problem/A
#     // Estado: AC          (AC | WA | TLE | MLE | RE | CE | WIP)
#     // Tags: dp, greedy
# ============================================================
set -euo pipefail

ROOT="$(git -C "$(dirname "$(readlink -f "$0")")" rev-parse --show-toplevel)"
cd "$ROOT"

TEMPLATE="library/plantilla.cpp"
LOG="LOG.md"
SRC_RE='\.(cpp|cc|c|py|java|kt|rs)$'      # extensiones que cuentan como solución
SKIP_RE='^(library|scripts|pruebas)/'     # carpetas que no son problemas
HOY="$(date +%F)"

# Sin los avisos "LF will be replaced by CRLF" (son inofensivos y ensucian la salida)
git() { command git -c core.safecrlf=false "$@"; }

ayuda() {
  cat <<'EOF'
cpn - ayudante para el cp-notebook

  cpn new cf 2050a [tags]               problems/codeforces/2050/a.cpp  (+ URL)
  cpn new ac abc438a [tags]             problems/atcoder/abc438/a.cpp   (+ URL)
  cpn new cses 1633 dice-combinations   problems/cses/1633-dice-combinations.cpp (+ URL)
  cpn new uva 10020 minimal-coverage    problems/uva/10020-minimal-coverage.cpp  (+ URL)
  cpn new lc 84 largest-rectangle-in-histogram    problems/leetcode/84-...cpp (+ URL)
  cpn new spoj divsum divisor-summation problems/spoj/divsum-divisor-summation.cpp (+ URL)
  cpn new <juez> <nombre> [tags]        problems/<juez>/<nombre>.cpp (omegaup, usaco, coci...)
  cpn new <url de CF o AtCoder> [tags]  deduce la ruta desde la URL
  cpn new contest <carpeta> a b c ...   contests/<carpeta>/a.cpp, b.cpp, c.cpp ...
  cpn new <ruta> [url] [tags]           forma larga (como antes)

  cpn ac [archivo]      Cambia 'Estado: WIP' a AC (sin archivo: el WIP modificado más reciente)
  cpn ac -c [archivo]   AC + commit + push (todo en uno, más rápido)
  cpn save [-n]         Registra en LOG.md, hace commits y push (automático)
                          -n  simulación: muestra lo que haría, sin cambiar nada
  cpn hoy               Muestra lo registrado hoy en LOG.md
  cpn stats             Muestra el total de problemas por estado

  VARIABLE DE ENTORNO:
  CPN_OPEN=1            Abre en VS Code al crear problema: CPN_OPEN=1 cpn new cf 2050a

  Los nombres se pasan a kebab-case solos: "Dice Combinations" -> dice-combinations
EOF
}

# Traduce la abreviatura del veredicto. Deja el resultado en DESC (sin subshell).
descripcion() {
  case "$1" in
    AC)  DESC="Aceptado" ;;
    WA)  DESC="Respuesta incorrecta" ;;
    TLE) DESC="Tiempo límite excedido" ;;
    MLE) DESC="Memoria límite excedida" ;;
    RE)  DESC="Error en tiempo de ejecución" ;;
    CE)  DESC="Error de compilación" ;;
    WIP) DESC="En progreso" ;;
    *)   DESC="Estado desconocido" ;;
  esac
}

# Lee el encabezado (primeras 15 líneas) usando solo bash, sin abrir procesos.
# Deja el resultado en H_ESTADO, H_URL y H_TAGS.
leer_encabezado() {
  H_ESTADO="" H_URL="" H_TAGS=""
  local line k v n=0
  [[ -f "$1" ]] || return 0
  while (( n < 15 )) && { IFS= read -r line || [[ -n "$line" ]]; }; do
    n=$((n+1))
    line="${line%$'\r'}"
    [[ "$line" =~ ^[[:space:]]*(//|#)[[:space:]]*([A-Za-z]+)[[:space:]]*:[[:space:]]*(.*)$ ]] || continue
    k="${BASH_REMATCH[2],,}"
    v="${BASH_REMATCH[3]}"
    v="${v%"${v##*[![:space:]]}"}"       # quita espacios al final
    case "$k" in
      estado|status)     [[ -z "$H_ESTADO" ]] && H_ESTADO="$v" ;;
      problema|link|url) [[ -z "$H_URL"    ]] && H_URL="$v" ;;
      tags)              [[ -z "$H_TAGS"   ]] && H_TAGS="$v" ;;
    esac
  done < "$1"
  H_ESTADO="${H_ESTADO%%[[:space:]]*}"
  H_ESTADO="${H_ESTADO^^}"
  return 0
}

# "Dice Combinations" / "dice_combinations" -> "dice-combinations". Resultado en KEBAB.
kebab() {
  KEBAB="${1,,}"
  KEBAB="${KEBAB//[ _]/-}"
}

# Crea un archivo nuevo con encabezado + plantilla. Devuelve 1 si ya existía.
crear_archivo() {
  local ruta="$1" url="${2:-}" tags="${3:-}"
  [[ "$ruta" == *.* ]] || ruta="$ruta.cpp"
  if [[ -e "$ruta" ]]; then
    echo "Ya existe: $ruta (no se sobrescribió)"
    return 1
  fi
  mkdir -p "$(dirname "$ruta")"
  # El encabezado usa el mismo fin de línea que la plantilla (CRLF en Windows)
  local primera="" eol=$'\n'
  IFS= read -r primera < "$TEMPLATE" || true
  [[ "$primera" == *$'\r' ]] && eol=$'\r\n'
  {
    printf '// Problema: %s%s// Estado: WIP%s// Tags: %s%s// Fecha: %s%s%s' \
      "$url" "$eol" "$eol" "$tags" "$eol" "$HOY" "$eol" "$eol"
    cat "$TEMPLATE"
  } > "$ruta"
  echo "Creado: $ruta"
  [[ -n "$url"  ]] && echo "  Enunciado: $url"
  [[ -n "$tags" ]] && echo "  Tags: $tags"
  CREADOS+=("$ruta")
  return 0
}

cmd_new() {
  if (( $# == 0 )); then ayuda; exit 1; fi
  if [[ ! -f "$TEMPLATE" ]]; then
    echo "Error: no se encontró la plantilla en '$TEMPLATE'."
    exit 1
  fi
  CREADOS=()
  local juez="${1,,}" ruta="" url="" tags=""

  case "$juez" in
    cf|codeforces)
      [[ "${2:-}" =~ ^([0-9]+)/?([A-Za-z][0-9]*)$ ]] \
        || { echo "Uso: cpn new cf <contest><letra> [tags]   (ej. cpn new cf 2050a)"; exit 1; }
      local c="${BASH_REMATCH[1]}" l="${BASH_REMATCH[2]}"
      ruta="problems/codeforces/$c/${l,,}.cpp"
      url="https://codeforces.com/contest/$c/problem/${l^^}"
      tags="${3:-}" ;;

    ac|atcoder)
      [[ "${2:-}" =~ ^([A-Za-z]+[0-9]+)[/_]?([A-Za-z][0-9]*)$ ]] \
        || { echo "Uso: cpn new ac <concurso><letra> [tags]   (ej. cpn new ac abc438a)"; exit 1; }
      local c="${BASH_REMATCH[1],,}" l="${BASH_REMATCH[2],,}"
      ruta="problems/atcoder/$c/$l.cpp"
      url="https://atcoder.jp/contests/$c/tasks/${c}_$l"
      tags="${3:-}" ;;

    cses|uva|lc|leetcode)
      [[ "${2:-}" =~ ^[0-9]+$ && -n "${3:-}" ]] \
        || { echo "Uso: cpn new $juez <id> <nombre> [tags]   (ej. cpn new cses 1633 dice-combinations)"; exit 1; }
      kebab "$3"
      case "$juez" in
        cses)        ruta="problems/cses/$2-$KEBAB.cpp"; url="https://cses.fi/problemset/task/$2" ;;
        uva)         ruta="problems/uva/$2-$KEBAB.cpp";  url="https://vjudge.net/problem/UVA-$2" ;;
        lc|leetcode) ruta="problems/leetcode/$2-$KEBAB.cpp"; url="https://leetcode.com/problems/$KEBAB/" ;;
      esac
      tags="${4:-}" ;;

    spoj)
      [[ -n "${2:-}" ]] || { echo "Uso: cpn new spoj <codigo> [nombre] [tags]   (ej. cpn new spoj divsum divisor-summation)"; exit 1; }
      local code="${2,,}"
      if [[ -n "${3:-}" ]]; then kebab "$3"; ruta="problems/spoj/$code-$KEBAB.cpp"; else ruta="problems/spoj/$code.cpp"; fi
      url="https://www.spoj.com/problems/${code^^}/"
      tags="${4:-}" ;;

    contest)
      [[ -n "${2:-}" && -n "${3:-}" ]] \
        || { echo "Uso: cpn new contest <carpeta> <letra> [letra...]   (ej. cpn new contest icpc/mx/2027/1ra a b c)"; exit 1; }
      local dir="contests/${2#contests/}" l
      dir="${dir%/}"
      shift 2
      for l in "$@"; do crear_archivo "$dir/${l,,}.cpp" || true; done
      abrir; return ;;

    http*://*)
      if [[ "$1" =~ codeforces\.com/(contest|problemset/problem)/([0-9]+)/(problem/)?([A-Za-z][0-9]*) ]]; then
        local c="${BASH_REMATCH[2]}" l="${BASH_REMATCH[4]}"
        ruta="problems/codeforces/$c/${l,,}.cpp"
      elif [[ "$1" =~ codeforces\.com/gym/([0-9]+)/problem/([A-Za-z][0-9]*) ]]; then
        ruta="problems/codeforces/gym/${BASH_REMATCH[1]}/${BASH_REMATCH[2],,}.cpp"
      elif [[ "$1" =~ atcoder\.jp/contests/([A-Za-z0-9]+)/tasks/[A-Za-z0-9]+_([A-Za-z][0-9]*) ]]; then
        ruta="problems/atcoder/${BASH_REMATCH[1],,}/${BASH_REMATCH[2],,}.cpp"
      else
        echo "No reconozco esa URL. Usa la forma corta (cpn help) o: cpn new <ruta> <url> [tags]"
        exit 1
      fi
      url="$1"; tags="${2:-}" ;;

    */*|*.*)
      ruta="$1"; url="${2:-}"; tags="${3:-}" ;;

    *)
      # Otro juez sin ID: cpn new omegaup "Linda y sus libros" [tags]
      [[ -n "${2:-}" ]] || { ayuda; exit 1; }
      kebab "$2"
      ruta="problems/$juez/$KEBAB.cpp"
      tags="${3:-}" ;;
  esac

  crear_archivo "$ruta" "$url" "$tags" || exit 1
  abrir
}

# Abre en VS Code lo que se acaba de crear (si 'code' existe y CPN_OPEN=1)
abrir() {
  (( ${#CREADOS[@]} )) || return 0
  echo "Cuando lo resuelvas: cpn ac"
  # Solo abre si lo pides explícitamente: CPN_OPEN=1 cpn new cf 2050a
  if [[ "${CPN_OPEN:-0}" == "1" ]]; then
    command -v code >/dev/null && code "${CREADOS[@]}" || true
  fi
}

cmd_ac() {
  local commit=0 f="${1:-}"

  # Opción -c para AC + commit todo en uno
  if [[ "$f" == "-c" ]]; then commit=1; f="${2:-}"; fi

  if [[ -z "$f" ]]; then
    # El archivo en WIP modificado más recientemente
    local e st cand best="" best_t=0 t
    while IFS= read -r -d '' e; do
      st="${e:0:2}"; cand="${e:3}"
      if [[ "$st" == R* ]]; then IFS= read -r -d '' _ || true; fi
      [[ "$st" != *D* && "$cand" =~ $SRC_RE && ! "$cand" =~ $SKIP_RE ]] || continue
      leer_encabezado "$cand"
      [[ "$H_ESTADO" == WIP ]] || continue
      t="$(stat -c %Y -- "$cand")"
      if (( t > best_t )); then best_t=$t; best="$cand"; fi
    done < <(git status --porcelain -z -uall)
    if [[ -z "$best" ]]; then
      echo "No encontré ningún archivo modificado en WIP. Usa: cpn ac <archivo>"
      exit 1
    fi
    f="$best"
  fi
  [[ -f "$f" ]] || { echo "No existe: $f"; exit 1; }
  leer_encabezado "$f"
  if [[ "$H_ESTADO" == AC ]]; then echo "$f ya estaba en AC."; return; fi
  # -b: modo binario, conserva los finales de línea CRLF en Windows
  sed -b -i -E '1,15s#^([[:space:]]*//[[:space:]]*Estado[[:space:]]*:[[:space:]]*)[A-Za-z]+#\1AC#' "$f"
  echo "AC: $f"

  if (( commit )); then
    # AC + commit + push todo en uno
    nombre="${f%.*}"
    git add "$f"
    if git commit -q -m "ac: $nombre"; then
      echo "Commit creado."
      if git push 2>/dev/null; then
        echo "✓ Push completado."
      else
        echo "⚠️  Error en push. Commit guardado localmente. Ejecuta: git push"
      fi
    fi
  else
    echo "Ahora: cpn save -p  (o  cpn ac -c para todo en uno)"
  fi
}

asegurar_log() {
  if [[ ! -f "$LOG" ]]; then
    printf "# Registro diario de problemas\n\nEste archivo lo genera automáticamente \`cpn save\`.\n" > "$LOG"
    echo "Se creó $LOG."
  fi
  if ! grep -qx "## $HOY" "$LOG"; then
    printf "\n## %s\n\n" "$HOY" >> "$LOG"
  fi
}

cmd_save() {
  local push=1 dry=0
  while getopts "np" o; do
    case $o in
      n) dry=1 ;;
      p) push=1 ;;
      *) echo "Opción no válida. Uso: cpn save [-n]"; exit 1 ;;
    esac
  done

  # Asegura que git usa credential helper (evita pedir contraseña cada vez)
  local helper="$(git config credential.helper)"
  if [[ "$helper" != *"manager"* && "$helper" != *"cache"* ]]; then
    git config --global credential.helper manager-core 2>/dev/null || git config --global credential.helper cache
  fi

  # 1. Clasificar los cambios pendientes en soluciones y archivos de apoyo
  local -a fuentes=() otros=()
  local -A es_nuevo=()
  while IFS= read -r -d '' e; do
    local st="${e:0:2}" f="${e:3}"
    # En renombres, git pone la ruta vieja como una entrada aparte: se omite
    if [[ "$st" == R* ]]; then IFS= read -r -d '' _ || true; fi
    [[ "$f" == "$LOG" ]] && continue
    if [[ "$st" != *D* && "$f" =~ $SRC_RE && ! "$f" =~ $SKIP_RE ]]; then
      fuentes+=("$f")
      [[ "$st" == "??" || "$st" == A* ]] && es_nuevo["$f"]=1
    else
      otros+=("$f")
    fi
  done < <(git status --porcelain -z -uall)

  if (( ${#fuentes[@]} == 0 && ${#otros[@]} == 0 )); then
    echo "No hay cambios pendientes: nada que registrar."
    if (( push )); then echo "Haciendo push de los commits que ya existían..."; git push; fi
    return
  fi

  (( dry )) && echo "MODO SIMULACIÓN: no se modificará LOG.md ni se harán commits."
  echo "Fecha del registro: $HOY"
  echo "Soluciones detectadas: ${#fuentes[@]} | Archivos de apoyo: ${#otros[@]}"
  echo

  (( dry )) || asegurar_log

  # 2. Un commit por cada solución, con su línea en LOG.md
  local n_ac=0 n_tot=0
  for f in "${fuentes[@]}"; do
    local estado url tags nombre tipo linea msg
    leer_encabezado "$f"
    estado="${H_ESTADO:-WIP}"; url="$H_URL"; tags="$H_TAGS"
    descripcion "$estado"
    nombre="${f%.*}"
    if [[ -n "${es_nuevo[$f]:-}" ]]; then tipo="primer intento"; else tipo="reintento"; fi

    linea="- [$estado] $DESC: [\`$nombre\`](${f// /%20}) ($tipo)"
    [[ -n "$tags" ]] && linea+=" | Tags: $tags"
    [[ -n "$url"  ]] && linea+=" | [Enunciado]($url)"
    msg="$estado ($DESC): $nombre - $tipo"

    n_tot=$((n_tot+1)); [[ "$estado" == AC ]] && n_ac=$((n_ac+1))

    if (( dry )); then
      echo "Se haría el commit: $msg"
      continue
    fi

    echo "$linea" >> "$LOG"
    git add -- "$f" "$LOG"
    git commit -q -m "$msg" -m "Fecha: $HOY
Archivo: $f
Estado: $estado ($DESC)${tags:+
Tags: $tags}${url:+
Enunciado: $url}" -- "$f" "$LOG"
    echo "Commit creado: $msg"
  done

  # 3. Un solo commit para todo lo que no es solución (PDFs, notas, etc.)
  if (( ${#otros[@]} )); then
    if (( dry )); then
      echo "Se haría un commit de archivos de apoyo con:"
      printf '    %s\n' "${otros[@]}"
    else
      git add -A -- "${otros[@]}"
      git commit -q -m "chore: archivos de apoyo del $HOY" -- "${otros[@]}"
      echo "Commit creado: archivos de apoyo (${#otros[@]} archivo(s))"
    fi
  fi

  # 4. Resumen
  echo
  echo "Resumen del día: $n_tot problema(s) registrado(s), $n_ac aceptado(s) (AC)."
  if (( dry )); then return; fi
  if (( push )); then
    echo "Haciendo push..."
    if git push 2>/dev/null; then
      echo "Push completado."
    else
      echo "⚠️  Error en push. Los commits están guardados localmente."
      echo "   Ejecuta: git push"
    fi
  else
    echo "Los commits están listos. Ejecuta: git push"
  fi
}

cmd_hoy() {
  if [[ ! -f "$LOG" ]] || ! grep -qx "## $HOY" "$LOG"; then
    echo "Todavía no hay nada registrado hoy ($HOY)."
    return
  fi
  awk -v d="## $HOY" '$0==d{p=1;print;next} /^## /{p=0} p' "$LOG"
}

cmd_stats() {
  if [[ ! -f "$LOG" ]]; then
    echo "Aún no existe $LOG. Se crea la primera vez que ejecutas 'cpn save'."
    return
  fi
  echo "Días con actividad: $(grep -c '^## ' "$LOG")"
  echo "Registros por estado:"
  grep -oE '^- \[[A-Z]+\]' "$LOG" | grep -oE '[A-Z]+' | sort | uniq -c | sort -rn \
    | while read -r n e; do descripcion "$e"; printf "  %-4s %-30s %s\n" "$e" "($DESC)" "$n"; done
}

case "${1:-}" in
  new)   shift; cmd_new "$@" ;;
  ac)    shift; cmd_ac "$@" ;;
  save)  shift; cmd_save "$@" ;;
  hoy)   cmd_hoy ;;
  stats) cmd_stats ;;
  *)     ayuda ;;
esac

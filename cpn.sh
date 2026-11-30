#!/usr/bin/env bash
# ============================================================
#  cpn - ayudante para el cp-notebook
#
#  Comandos:
#    cpn new <ruta> [url] [tags]   Crea un problema nuevo a partir de la plantilla.
#    cpn save [-p] [-n]            Registra en LOG.md y hace un commit por problema.
#                                    -p  hace push al terminar
#                                    -n  simulación: muestra lo que haría, sin cambiar nada
#    cpn hoy                       Muestra lo registrado hoy en LOG.md.
#    cpn stats                     Muestra el total de problemas por estado.
#
#  Cada solución lleva un encabezado como este (cpn new lo crea solo):
#     // Problema: https://codeforces.com/contest/1062/problem/A
#     // Estado: AC          (AC | WA | TLE | MLE | RE | WIP)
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

# Traduce la abreviatura del veredicto a una descripción legible
descripcion() {
  case "$1" in
    AC)  echo "Aceptado" ;;
    WA)  echo "Respuesta incorrecta" ;;
    TLE) echo "Tiempo límite excedido" ;;
    MLE) echo "Memoria límite excedida" ;;
    RE)  echo "Error en tiempo de ejecución" ;;
    CE)  echo "Error de compilación" ;;
    WIP) echo "En progreso" ;;
    *)   echo "Estado desconocido" ;;
  esac
}

# Lee un campo del encabezado (primeras 15 líneas). Ej.: campo archivo 'Estado' -> AC
campo() {
  head -n 15 "$1" 2>/dev/null \
    | grep -i -m1 -E "^[[:space:]]*(//|#)[[:space:]]*($2)[[:space:]]*:" \
    | sed -E "s/^[^:]*:[[:space:]]*//; s/[[:space:]]+$//" || true
}

cmd_new() {
  local ruta="${1:-}" url="${2:-}" tags="${3:-}"
  if [[ -z "$ruta" ]]; then
    echo "Uso: cpn new <ruta> [url] [tags]"
    echo "Ejemplo: cpn new problems/codeforces/2050/a https://codeforces.com/contest/2050/problem/A \"math, greedy\""
    exit 1
  fi
  [[ "$ruta" == *.* ]] || ruta="$ruta.cpp"
  if [[ -e "$ruta" ]]; then
    echo "Error: el archivo '$ruta' ya existe. No se sobrescribió."
    exit 1
  fi
  if [[ ! -f "$TEMPLATE" ]]; then
    echo "Error: no se encontró la plantilla en '$TEMPLATE'."
    exit 1
  fi
  mkdir -p "$(dirname "$ruta")"
  {
    echo "// Problema: $url"
    echo "// Estado: WIP"
    echo "// Tags: $tags"
    echo "// Fecha: $HOY"
    echo
    cat "$TEMPLATE"
  } > "$ruta"
  echo "Archivo creado: $ruta"
  echo "  Estado inicial: WIP (En progreso)"
  [[ -n "$url"  ]] && echo "  Enunciado: $url"
  [[ -n "$tags" ]] && echo "  Tags: $tags"
  echo "Cuando lo resuelvas, cambia la línea '// Estado: WIP' por '// Estado: AC'."
  command -v code >/dev/null && code "$ruta" || true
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
  local push=0 dry=0
  while getopts "pn" o; do
    case $o in
      p) push=1 ;;
      n) dry=1 ;;
      *) echo "Opción no válida. Uso: cpn save [-p] [-n]"; exit 1 ;;
    esac
  done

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
    local estado desc url tags nombre tipo linea msg
    estado="$(campo "$f" 'Estado|Status' | awk '{print toupper($1)}')"
    estado="${estado:-WIP}"
    desc="$(descripcion "$estado")"
    url="$(campo "$f" 'Problema|Link|URL')"
    tags="$(campo "$f" 'Tags')"
    nombre="${f%.*}"
    if [[ -n "${es_nuevo[$f]:-}" ]]; then tipo="primer intento"; else tipo="reintento"; fi

    linea="- [$estado] $desc: [\`$nombre\`](${f// /%20}) ($tipo)"
    [[ -n "$tags" ]] && linea+=" | Tags: $tags"
    [[ -n "$url"  ]] && linea+=" | [Enunciado]($url)"
    msg="$estado ($desc): $nombre - $tipo"

    n_tot=$((n_tot+1)); [[ "$estado" == AC ]] && n_ac=$((n_ac+1))

    if (( dry )); then
      echo "Se haría el commit: $msg"
      continue
    fi

    echo "$linea" >> "$LOG"
    git add -- "$f" "$LOG"
    git commit -q -m "$msg" -m "Fecha: $HOY
Archivo: $f
Estado: $estado ($desc)${tags:+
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
    git push
    echo "Push completado."
  else
    echo "Los commits están listos. Ejecuta 'git push' para subirlos."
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
    | while read -r n e; do printf "  %-4s %-30s %s\n" "$e" "($(descripcion "$e"))" "$n"; done
}

case "${1:-}" in
  new)   shift; cmd_new "$@" ;;
  save)  shift; cmd_save "$@" ;;
  hoy)   cmd_hoy ;;
  stats) cmd_stats ;;
  *)     sed -n '2,18p' "$0" | sed 's/^# \{0,1\}//' ;;
esac

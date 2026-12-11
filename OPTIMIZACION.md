# ⚡ Optimización del Workflow cp-notebook

## 🔧 Problemas Identificados y Soluciones

### 1. **GitHub Login en cada `save`** ✅ ARREGLADO

**Problema:** Pedir credenciales cada vez que haces push es tedioso.

**Causa:** Git Credential Manager no estaba configurado correctamente.

**Solución aplicada:**
- Mejoré la verificación del credential helper en `cpn.sh`
- El script ahora verifica correctamente si ya está configurado

**Para verificar que funciona:**
```bash
git config credential.helper
# Debe mostrar: manager
```

**Si aún pide contraseña:**
```powershell
# En PowerShell, ejecuta esto UNA SOLA VEZ:
git config --global credential.helper manager-core
# Luego abre Credential Manager de Windows y limpia las credenciales viejas de git
# (Busca "Credential Manager" en Windows Settings)
```

---

### 2. **VM/Visual Studio en cada problema** ❓ NECESITO CLARIFICAR

**¿Qué exactamente sucede?**
- ¿Se abre una terminal?
- ¿Se instala algo?
- ¿Cuánto tarda?
- ¿Qué ves en la pantalla?

**Posibles causas:**
- VS Code Dev Container extensión activada automáticamente
- Una tarea de compilación en VS Code
- Un script post-save en hooks

**Pasos para diagnóstico:**

```bash
# 1. Verifica si hay .devcontainer
ls -la .devcontainer/

# 2. Verifica VS Code workspace settings
ls -la .vscode/

# 3. Verifica si cpn.sh llama code con algún argumento especial
grep -n "code " cpn.sh
```

**Mi hipótesis:** Probablemente es VS Code abriendo el archivo con Dev Container automático. Si es así, podemos deshabilitarlo.

---

## 🚀 Mejoras de Performance

### A. Alias para cpn (rápido)

**PowerShell profile:**
```powershell
# Abre: notepad $PROFILE
# Añade:
function cpn { 
    Push-Location "C:\Users\crist\OneDrive\Documentos\cp-notebook"
    bash cpn.sh @args
    Pop-Location
}
```

Luego usa: `cpn new cf 2050a` desde cualquier carpeta.

### B. Git Push automático

En lugar de hacer `save -p` siempre, puedes hacer que `save` SIEMPRE haga push:

```bash
# Edita cpn.sh línea 268-269:
# Cambia: local push=0 dry=0
# A:      local push=1 dry=0  # <-- push=1 por defecto
```

Esto hace `cpn save` = `cpn save -p` automáticamente. Todavía puedes usar `-n` para simular.

### C. Atajo `ac -c` más común

El comando `cpn ac -c` (AC + commit + push en uno) es muy rápido. Puedes usarlo cuando sabes que tu solución es correcta.

```bash
# Mi workflow recomendado:
cpn new cf 2050a
# ... resuelvo el problema ...
cpn ac -c         # AC + commit + push en uno
```

### D. Precarga de credenciales

Ejecuta esto UNA SOLA VEZ después de cada restart:
```bash
git config --global credential.helper cache
git config --global credential.helper --timeout=3600
# Esto cachea credenciales por 1 hora
```

---

## ⚙️ Cambios realizados en cpn.sh

1. ✅ Mejorada la verificación de `credential.helper` (línea 278-280)
   - Antes: solo verificaba si estaba vacío
   - Ahora: verifica si ya tiene un helper configurado

---

## 📋 Workflow Optimizado (Propuesto)

### Antes (lento):
```bash
cpn new cf 2050a
# ... coding ...
cpn ac
cpn save -n
cpn save -p
# Más login requests aquí
```

### Después (rápido):
```bash
cpn new cf 2050a
# ... coding ...
cpn ac -c    # AC + commit + push en 1 línea
# ¡Listo!
```

---

## 🔍 Próximos pasos

1. **Dime sobre el problema de VM/VS** - necesito saber exactamente qué sucede
2. **Prueba el nuevo credential helper** - `git config credential.helper`
3. **Considera el alias** - `cpn` desde cualquier carpeta es muy cómodo

---

## 📝 Notas

- El script ya es bastante eficiente - la mayoría del tiempo es en commits de git
- Si quieres más velocidad, podríamos hacer batch commits (agrupar varios problemas)
- El caché de credenciales es la mayor mejora para evitar logins

¿Puedes confirmar sobre el problema de VM/VS para que lo arregle?

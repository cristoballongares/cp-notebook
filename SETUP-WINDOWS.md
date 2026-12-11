# ⚙️ Setup para Windows (Git + PowerShell)

## 1️⃣ Configurar Git Credential Manager (Eliminar logins)

Ejecuta esto **UNA SOLA VEZ** en PowerShell:

```powershell
# Usar Git Credential Manager Core (el mejor para Windows)
git config --global credential.helper manager-core

# Si no funciona, usar cache:
git config --global credential.helper cache
git config --global credential.cache.daemon.timeout 3600  # cache por 1 hora
```

**Verificar que funcionó:**
```powershell
git config credential.helper
# Debe mostrar: manager-core (o cache)
```

**Si sigue pidiendo contraseña:**

1. Abre Windows Credential Manager:
   ```powershell
   # Presiona Win+R, escribe:
   control /name Microsoft.CredentialManager
   ```

2. Busca `git:https://github.com` y **elimina cualquier entrada vieja**

3. Luego vuelve a hacer push - git te pedirá credenciales UNA sola vez y las guardará

---

## 2️⃣ Crear alias `cpn` en PowerShell (Opcional, muy cómodo)

Abre tu perfil de PowerShell:

```powershell
notepad $PROFILE
```

Pega esto al final:

```powershell
# ============================================================
# cpn alias - competitive programming notebook
# ============================================================
function cpn {
    $repoPath = "C:\Users\crist\OneDrive\Documentos\cp-notebook"
    Push-Location $repoPath
    try {
        & bash cpn.sh @args
    }
    finally {
        Pop-Location
    }
}

# Alias para abrir con VS Code (si lo necesitas):
function cpn-code {
    $Env:CPN_OPEN = "1"
    cpn @args
}

# ============================================================
```

Guarda el archivo (Ctrl+S) y reinicia PowerShell.

**Ahora puedes usar desde cualquier carpeta:**
```powershell
cpn new cses 1713 counting-divisors
cpn ac
cpn save
cpn hoy
cpn stats

# Si necesitas VS Code:
cpn-code new cf 2050a    # Abre VS Code (descarga VS Code Server)
```

---

## 3️⃣ Deshabilitar VS Code Server (Si no quieres WSL)

Si no usas WSL y solo quieres VS Code nativo en Windows:

**Opción A: Cambiar VS Code a Windows (recomendado)**

1. Abre VS Code
2. Presiona `Ctrl+Shift+P`
3. Escribe: `Remote-Containers: Reopen Locally`
4. Esto cambiará a Windows nativo (sin WSL)

**Opción B: Deshabilitar la extensión Remote WSL**

1. En VS Code, presiona `Ctrl+Shift+X`
2. Busca "Remote - WSL"
3. Presiona el botón ⚙️ y selecciona "Disable" o "Uninstall"

---

## 4️⃣ Workflow Rápido (Checklist)

Después de este setup, tu workflow será:

```powershell
# Crear problema (SIN descargar VS Code Server)
cpn new cses 1713 counting-divisors

# (abres VS Code manualmente cuando quieras)

# Marcar como AC
cpn ac

# Guardar todo (NO pide contraseña, recuerda del primer setup)
cpn save

# Listo en 3 líneas de código
```

---

## 5️⃣ Troubleshooting

### "Git pide contraseña cada vez"
```powershell
# Verifica que credential.helper esté bien configurado
git config --global credential.helper
# Debe mostrar algo

# Si no muestra nada:
git config --global credential.helper manager-core

# Luego limpia el Credential Manager de Windows (mira paso 2)
```

### "VS Code Server tarda muchísimo"
```powershell
# Dos opciones:

# 1. Usa cpn SIN abrir VS Code
cpn new cses 1713 counting-divisors
# Abre VS Code manualmente después

# 2. O desactiva WSL (mira "Deshabilitar VS Code Server" arriba)
```

### "No funciona el alias `cpn`"
```powershell
# Verifica que el perfil se cargó
notepad $PROFILE
# Asegúrate de que haya algo al final

# Si PowerShell dice que no puede ejecutar scripts, ejecuta esto UNA VEZ:
Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser
```

---

## 📋 Resumen de cambios

| Problema | Solución | Tiempo |
|----------|----------|--------|
| Login en GitHub | Credential Manager | Primera vez: 10s, después: 0s |
| VS Code tardío | No abrir automáticamente | Ahorra 5-10s por problema |
| Dificultad de usar cpn | Alias PowerShell | 1-2 min de setup |

**Total estimado:** 30 minutos de setup → workflow x3 más rápido 🚀

---

## ✅ Setup Completo Checklist

- [ ] Ejecutar: `git config --global credential.helper manager-core`
- [ ] Crear el alias en `$PROFILE`
- [ ] Reiniciar PowerShell
- [ ] Probar: `cpn new cf 2050a`
- [ ] Probar: `cpn ac -c` (debe hacer push sin pedir contraseña)
- [ ] (Opcional) Deshabilitar VS Code Server para WSL

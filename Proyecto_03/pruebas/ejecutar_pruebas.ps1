# Ejecuta en Windows los casos de uso funcionales 1, 2 y 3 y compara con las salidas esperadas.
# Uso (desde la raiz del proyecto, despues de mingw32-make):   .\pruebas\ejecutar_pruebas.ps1
# Cada caso corre sobre COPIAS de datos (pruebas\datos_p2 o datos vacios): datos\ nunca se modifica.
# Los casos 4, 5 y 6 se prueban compilando (ver README_V3.md) o con "bash pruebas/ejecutar_pruebas.sh".
$raiz = Split-Path -Parent $PSScriptRoot
Set-Location $raiz
if (-not (Test-Path ".\taller_app.exe")) { Write-Host "Falta taller_app.exe: ejecute mingw32-make primero"; exit 1 }
$p = "pruebas"
$trabajo = "$p\_trabajo"
$R = "$p\caso2_regresion"
if (Test-Path "$p\_obtenidas") { Remove-Item -Recurse -Force "$p\_obtenidas" }
New-Item -ItemType Directory -Force "$p\_obtenidas" | Out-Null
$script:fallas = 0

function Resultado($ok, $texto) {
    if ($ok) { Write-Host "  PASA   $texto" } else { Write-Host "  FALLA  $texto"; $script:fallas++ }
}

function Initialize-Trabajo() {
    if (Test-Path $trabajo) { Remove-Item -Recurse -Force $trabajo }
    New-Item -ItemType Directory $trabajo | Out-Null
}

# ---------- Casos 1 y 3: salida esperada + ningun .bin cambia ----------
function Invoke-Simple($nombre, $esperada, $entrada) {
    Initialize-Trabajo
    Copy-Item -Recurse "$p\datos_p2" "$trabajo\datos"
    # Rutas relativas desde pruebas\_trabajo (evita problemas con espacios en la ruta del proyecto)
    Push-Location $trabajo
    cmd /c "..\..\taller_app.exe < ..\$entrada > ..\_obtenidas\$nombre.txt"
    Pop-Location
    $dif = Compare-Object (Get-Content "$p\$esperada") (Get-Content "$p\_obtenidas\$nombre.txt")
    Resultado ($null -eq $dif) "${nombre}: la salida coincide con la esperada"
    $igual = $true
    foreach ($b in Get-ChildItem "$p\datos_p2\*.bin") {
        if ((Get-FileHash $b.FullName).Hash -ne (Get-FileHash "$trabajo\datos\$($b.Name)").Hash) { $igual = $false }
    }
    Resultado $igual "${nombre}: ningun .bin cambio"
}

Write-Host "== Caso 1: compatibilidad con los .bin del Proyecto 2"
Invoke-Simple "caso1" "caso1_compatibilidad_salida.txt" "caso1_compatibilidad_entrada.txt"
Write-Host "== Caso 3: setters que protegen el objeto"
Invoke-Simple "caso3" "caso3_setters_salida.txt" "caso3_setters_entrada.txt"

# ---------- Caso 2: regresion contra el Proyecto 2 ----------
Write-Host "== Caso 2: regresion contra el Proyecto 2 (18 ejecuciones encadenadas)"
$hoy = Get-Date -Format "yyyy-MM-dd"
$gen = (Get-Content "$R\fecha_generacion.txt" -TotalCount 1).Trim()
# La fecha del dia y el nombre del backup cambian en cada ejecucion: se igualan antes de comparar
function Normalizar($lineas, $fecha) {
    $lineas | ForEach-Object {
        ($_ -replace 'backup_\d{4}-\d{2}-\d{2}_\d{2}-\d{2}', 'backup_<FECHA>') -replace [regex]::Escape($fecha), '<HOY>'
    }
}
function Cmp2($n) {
    $esp = Normalizar (Get-Content "$R\salida_p2_$n.txt") $gen
    $obt = Normalizar (Get-Content "$p\_obtenidas\c2_$n.txt") $hoy
    Resultado ($null -eq (Compare-Object $esp $obt)) "caso 2 / ${n}: salida identica a la del P2"
}
# Corre el programa dentro de pruebas\_trabajo\<sub> (3 niveles bajo la raiz); devuelve el codigo de salida
function Ejec($sub, $n) {
    Push-Location "$trabajo\$sub"
    cmd /c "..\..\..\taller_app.exe < ..\..\caso2_regresion\entrada_$n.txt > ..\..\_obtenidas\c2_$n.txt 2>&1"
    $codigo = $LASTEXITCODE
    Pop-Location
    return $codigo
}

Initialize-Trabajo
foreach ($d in "poblar", "cadena", "v9") { New-Item -ItemType Directory "$trabajo\$d" | Out-Null }

# origen de datos para las validaciones (9a-9c): el que genera la entrada de "poblar"
$null = Ejec "poblar" "0_poblar"; Cmp2 "0_poblar"

# cadena de casos de uso 1 a 8, partiendo de datos vacios
foreach ($n in "1a","1b","2","3a","3b","3c","4a","4b","5a","5b","6","7a") { $null = Ejec "cadena" $n; Cmp2 $n }
New-Item -ItemType Directory "$trabajo\cadena\datos_antes" | Out-Null
Copy-Item "$trabajo\cadena\datos\*.bin" "$trabajo\cadena\datos_antes"
$backup = Get-ChildItem "$trabajo\cadena" -Directory -Filter "backup_*" | Select-Object -First 1
Copy-Item "$($backup.FullName)\vehiculos.bin" "$trabajo\cadena\datos\vehiculos.bin" -Force   # CU7 paso 3
$null = Ejec "cadena" "7b"; Cmp2 "7b"
Copy-Item "$trabajo\cadena\datos_antes\*.bin" "$trabajo\cadena\datos" -Force
$null = Ejec "cadena" "8"; Cmp2 "8"

# validaciones 9a-9c sobre copias de los datos poblados
$v9 = "$trabajo\v9"
Copy-Item -Recurse "$trabajo\poblar\datos" "$v9\datos"
$null = Ejec "v9" "9a"; Cmp2 "9a"
Remove-Item -Recurse -Force "$v9\datos"; Copy-Item -Recurse "$trabajo\poblar\datos" "$v9\datos"
Remove-Item "$v9\datos\vehiculos.bin", "$v9\datos\ordenes.bin"
$null = Ejec "v9" "9b"; Cmp2 "9b"
Remove-Item -Recurse -Force "$v9\datos"; Copy-Item -Recurse "$trabajo\poblar\datos" "$v9\datos"
$bytes = [System.IO.File]::ReadAllBytes("$trabajo\poblar\datos\mecanicos.bin")
[System.IO.File]::WriteAllBytes((Join-Path (Resolve-Path $v9).Path "datos\mecanicos.bin"), $bytes[0..4])
$codigo = Ejec "v9" "9c"
Add-Content "$p\_obtenidas\c2_9c.txt" "codigo de salida del programa: $codigo   (se esperaba 1)"
Cmp2 "9c"

Write-Host ""
if ($script:fallas -eq 0) { Write-Host "TODO PASA" } else { Write-Host "$($script:fallas) prueba(s) fallaron" }
exit $script:fallas

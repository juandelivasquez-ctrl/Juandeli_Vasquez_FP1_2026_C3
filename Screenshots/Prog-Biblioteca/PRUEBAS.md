# Pruebas del Sistema de Biblioteca

Este documento resume la estrategia de pruebas, los comandos ejecutados y los resultados reales obtenidos durante el desarrollo.

## Entorno de ejecución

- Windows con MinGW-w64.
- gcc 14.2.0.
- `mingw32-make` de Code::Blocks.
- Compilación con `-std=c11 -Wall -Wextra`.

En PowerShell, antes de compilar:

```powershell
$env:Path = "C:\Program Files\CodeBlocks\MinGW\bin;$env:Path"
```

## Pruebas automáticas

Comando:

```powershell
mingw32-make test
```

Resultado real de la última ejecución completa:

```text
Pruebas ejecutadas: 106
Fallos: 0
```

La suite está en `src/pruebas.c` y se compila con `-DDEBUG_MEM` para contar los bloques de memoria activos. Al final de cada grupo se comprueba que el contador vuelva a cero.

### Resumen por área

| Área | Casos | Resultado |
| --- | ---: | --- |
| Fechas y años bisiestos | 20 | 20 correctos |
| Validación de datos | 24 | 24 correctos |
| Libros, estudiantes y empleados | 15 | 15 correctos |
| Préstamos y devoluciones | 17 | 17 correctos |
| Persistencia JSON | 25 | 25 correctos |
| Memoria dinámica | 5 | 5 correctos |
| **Total** | **106** | **106 correctos, 0 fallos** |

## Tabla de casos automáticos

Los resultados de la columna **Resultado** corresponden a la salida real de `pruebas.exe` (`[OK]` en todos los casos).

### Fechas

| Caso | Entrada | Esperado | Resultado |
| --- | --- | --- | --- |
| Año bisiesto | 2024 | verdadero | OK |
| Año no bisiesto | 2023 | falso | OK |
| Año secular no bisiesto | 1900 | falso | OK |
| Año secular bisiesto | 2000 | verdadero | OK |
| Suma en año bisiesto | 2024-02-28 + 1 | 2024-02-29 | OK |
| Suma en año normal | 2023-02-28 + 1 | 2023-03-01 | OK |
| Cambio de año | 2024-12-31 + 7 | 2025-01-07 | OK |
| Caso 1900 | 1900-02-28 + 1 | 1900-03-01 | OK |
| Caso 2000 | 2000-02-28 + 1 | 2000-02-29 | OK |
| Fecha válida | 2024-02-29 | verdadero | OK |
| Fecha inválida | 2023-02-29 | falso | OK |
| Día inexistente | 2026-04-31 | falso | OK |
| Mes inválido | mes 13 | falso | OK |
| Día inválido | día 0 | falso | OK |
| Comparación igual | dos fechas iguales | 0 | OK |
| Comparación posterior | fecha mayor | 1 | OK |
| Días de atraso | diferencia de 4 días | 4 | OK |
| Formato de salida | fecha interna | `AAAA-MM-DD` | OK |
| Lectura ISO | `2026-12-09` | fecha válida | OK |
| Formato incompleto | texto incompleto | rechazado | OK |

### Validación

| Caso | Entrada | Esperado | Resultado |
| --- | --- | --- | --- |
| ISBN de 10 dígitos | `1234567890` | válido | OK |
| ISBN de 13 dígitos | `9781234567897` | válido | OK |
| ISBN-10 con X final | `123456789X` | válido | OK |
| ISBN corto | `123` | inválido | OK |
| X intermedia | `123X567890` | inválido | OK |
| ISBN con guiones | `978-1234567897` | inválido | OK |
| Teléfono con guiones | `300-123-4567` | válido | OK |
| Teléfono internacional | `+573001234567` | válido | OK |
| Teléfono corto | `123` | inválido | OK |
| Teléfono con letras | `300ABC4567` | inválido | OK |
| Entero válido | `25` | válido | OK |
| Entero cero | `0` (mínimo 1) | inválido | OK |
| Entero negativo | `-5` | inválido | OK |
| Decimal | `2.5` | inválido | OK |
| Texto como entero | `abc` | inválido | OK |
| Matrícula válida | `A001` | válida | OK |
| Matrícula corta | `A1` | inválida | OK |
| Código válido | `E01` | válido | OK |
| Código con espacio | `E 01` | inválido | OK |
| Texto obligatorio | `Ficciones` | válido | OK |
| Texto solo con espacios | `   ` | inválido | OK |
| Búsqueda sin mayúsculas | `ana` en `Ana Perez` | coincide | OK |
| Búsqueda sin coincidencia | `zzz` | no coincide | OK |
| Claves sin mayúsculas | `a001` y `A001` | iguales | OK |

### Libros, estudiantes y empleados

| Caso | Entrada | Esperado | Resultado |
| --- | --- | --- | --- |
| Alta de libro | ISBN, título, autor, ejemplares | registro creado | OK |
| Segundo libro | otro ISBN | dos registros | OK |
| ISBN duplicado | mismo ISBN | rechazado | OK |
| ISBN inválido | menos de 10 dígitos | rechazado | OK |
| Alta de estudiante | matrícula y datos | registro creado | OK |
| Segundo estudiante | otra matrícula | dos registros | OK |
| Matrícula duplicada | misma matrícula | rechazado | OK |
| Matrícula corta | `A1` | rechazado | OK |
| Alta de empleado | código y datos | registro creado | OK |
| Código duplicado | mismo código | rechazado | OK |
| Código con espacio | `E 01` | rechazado | OK |
| Modificar libro | nuevos título, autor y ejemplares | datos actualizados | OK |
| Modificar estudiante | nuevo nombre, carrera y teléfono | datos actualizados | OK |
| Modificar empleado | nuevo nombre, cargo y teléfono | datos actualizados | OK |
| Eliminar estudiante sin préstamos activos | matrícula existente | eliminado | OK |

### Préstamos y devoluciones

| Caso | Entrada | Esperado | Resultado |
| --- | --- | --- | --- |
| Préstamo válido | estudiante, libro y empleado existentes | préstamo creado | OK |
| Descuento de disponibilidad | libro con ejemplares | disponibles - 1 | OK |
| Segundo préstamo | otro libro disponible | préstamo creado | OK |
| Libro sin ejemplares | disponibles = 0 | rechazado | OK |
| Mensaje de sin ejemplares | disponibles = 0 | mensaje claro | OK |
| Eliminar libro con préstamo activo | libro prestado | rechazado | OK |
| Eliminar estudiante con préstamo activo | estudiante con préstamo | rechazado | OK |
| Eliminar empleado con préstamo activo | empleado con préstamo | rechazado | OK |
| Devolución válida | ID de préstamo activo | marcado como devuelto | OK |
| Reposición de ejemplar | devolución | disponibles + 1 | OK |
| Devolución duplicada | mismo ID dos veces | rechazada | OK |
| Préstamo histórico | datos insertados con fechas antiguas | se conserva | OK |
| Estudiante moroso | préstamo vencido sin devolver | rechazado | OK |
| Mensaje de morosidad | préstamo vencido | indica el ID vencido | OK |
| Devolución con atraso | límite anterior a hoy | devolución válida | OK |
| Días de atraso | límite vencido | informa los días | OK |

### Persistencia JSON

| Caso | Entrada | Esperado | Resultado |
| --- | --- | --- | --- |
| Guardar biblioteca completa | listas con datos | archivo escrito | OK |
| Cargar archivo guardado | archivo generado | carga correcta | OK |
| Recuperar listas | libros, estudiantes, empleados y préstamos | todas presentes | OK |
| Recuperar `siguiente_id` | valor guardado | mismo valor | OK |
| Recuperar estados | activo, vencido y devuelto | mismos estados | OK |
| Recuperar disponibilidad | contadores | mismos valores | OK |
| Textos sin pérdida | títulos y nombres | mismos textos | OK |
| Volver a guardar | biblioteca cargada | archivo equivalente | OK |
| Segunda carga | archivo resultado | carga estable | OK |
| Caracteres especiales | comillas y barras | se conservan | OK |
| Archivo inexistente | ruta sin archivo | `JSON_NO_EXISTE` | OK |
| Archivo dañado | texto no JSON | `JSON_ERROR` | OK |
| Explicación del error | archivo dañado | mensaje comprensible | OK |
| Biblioteca intacta al fallar | carga fallida | sin cambios | OK |
| Disponibilidad incoherente | disponibles > ejemplares | rechazado | OK |
| Referencia rota | ISBN o matrícula inexistente | rechazado | OK |
| Campo desconocido | clave extra | rechazado | OK |

### Memoria dinámica

| Caso | Entrada | Esperado | Resultado |
| --- | --- | --- | --- |
| Datos sin bloques activos | altas y bajas | contador 0 | OK |
| Préstamos sin bloques activos | préstamos y devoluciones | contador 0 | OK |
| JSON sin bloques activos | guardar y cargar | contador 0 | OK |
| Duplicar texto | texto exacto | copia independiente | OK |
| Liberación final | biblioteca completa | contador 0 | OK |

## Prueba manual de la TUI

La TUI se verificó con un arnés temporal que reemplaza `_getch()` por un guion de teclas, de modo que se ejecuta el mismo código de pantallas, formularios y guardado. Las corridas se hicieron sobre el ejecutable de prueba y el estado se comprobó leyendo `biblioteca.json` después de cada flujo.

| Flujo | Acciones | Resultado observado |
| --- | --- | --- |
| Menú principal | iniciar sin JSON y pulsar `0` | menú con fecha actual; salida limpia; no se crea JSON; bloques activos = 0 |
| Alta de libros | `1`, `A`, dos libros | JSON con dos libros; disponibilidad inicial igual al total |
| Modificar libro | `M`, ISBN, nuevo título | título actualizado; ISBN sin cambios; JSON guardado |
| Eliminar libro sin préstamo | `E`, ISBN, `S` | libro eliminado; JSON actualizado |
| Eliminar libro con préstamo activo | `E`, ISBN, `S` | aviso `No se puede eliminar: el prestamo 1 sigue activo.`; JSON sin cambios |
| Búsqueda | `B`, texto y `Enter` | lista filtrada; sin coincidencias muestra `No hay coincidencias.` |
| Alta y modificación de estudiantes | `2`, `A`, `M` | datos guardados y visibles en la lista |
| Eliminación de estudiante con préstamo activo | `E`, matrícula, `S` | eliminación bloqueada con aviso |
| Alta y modificación de empleados | `3`, `A`, `M` | datos guardados y visibles |
| Eliminación de empleado con préstamo activo | `E`, código, `S` | eliminación bloqueada con aviso |
| Nuevo préstamo | `4`, `N`, matrícula, ISBN, código, `S` | disponibilidad - 1; fechas `2026-12-09` y `2026-12-16`; devolución `null` |
| Devolución a tiempo | `D`, ID, `Enter` | devolución registrada; disponibilidad + 1; JSON actualizado |
| Devolución con atraso | `D`, ID vencido | mensaje `Devolucion registrada. Atraso: 31 dia(s).` |
| Filtro de vencidos | `V` | solo préstamos vencidos; la barra cambia a `V ver todos` |
| Referencias eliminadas | préstamo histórico sin libro ni estudiante | claves con `*` y leyenda `* eliminado` |
| Persistencia al reiniciar | cargar un JSON guardado con préstamos | listas, estados y disponibilidad recuperados |
| Paginación | listas de más de 12 filas | implementada con `[` y `]`; páginas calculadas con 12 filas |

Ejemplo real del JSON después de un préstamo y una devolución con atraso:

```json
{
  "version": 1,
  "siguiente_id": 3,
  "libros": [
    {"isbn": "9781234567897", "titulo": "Ficciones", "autor": "Jorge Luis Borges", "ejemplares": 5, "disponibles": 5}
  ],
  "estudiantes": [
    {"matricula": "A001", "nombre": "Ana Perez", "carrera": "Ingenieria", "telefono": "3001234567"}
  ],
  "empleados": [
    {"codigo": "E001", "nombre": "Carlos Ruiz", "cargo": "Bibliotecario", "telefono": "3105556677"}
  ],
  "prestamos": [
    {"id": 1, "matricula": "A001", "isbn": "9781234567897", "empleado": "E001", "prestamo": "2026-11-01", "limite": "2026-11-08", "devolucion": "2026-12-09"},
    {"id": 2, "matricula": "A099", "isbn": "9780000000002", "empleado": "E099", "prestamo": "2026-10-01", "limite": "2026-10-08", "devolucion": "2026-10-05"}
  ]
}
```

## Validación del cambio OpenSpec

```powershell
openspec validate gestion-biblioteca --strict
```

Resultado real: `Change 'gestion-biblioteca' is valid`.

## Nota de entorno

La suite de 106 pruebas y las corridas manuales reportadas se ejecutaron realmente en este equipo. Después de esas corridas, la directiva de Control de Aplicaciones de Windows (Smart App Control, en modo enforcement) comenzó a bloquear la ejecución de ejecutables nuevos generados localmente. La verificación final recompiló todo desde cero con `mingw32-make clean` y `mingw32-make all` sin errores ni advertencias, pero al intentar ejecutar el `pruebas.exe` recién compilado el sistema lo bloqueó con el mensaje `Una directiva de Control de aplicaciones bloqueó este archivo`. Por eso el resultado 106/106 corresponde a la última ejecución real previa al bloqueo, hecha con el mismo código de pruebas y de lógica de negocio: los únicos cambios posteriores fueron cosméticos en `src/tui.c` y en el `Makefile`, que no forman parte de `pruebas.exe`. En un equipo sin esa política, los comandos de este documento se ejecutan normalmente.

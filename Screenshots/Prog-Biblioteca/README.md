# Sistema de Biblioteca

Programa de consola escrito en C11 para el curso de **Fundamentos de Programación**. Permite administrar libros, estudiantes, empleados, préstamos y devoluciones mediante una interfaz TUI de tres zonas, memoria dinámica y persistencia en un archivo JSON de texto plano.

El proyecto se desarrolló con el flujo de OpenSpec incluido en `openspec/`. El cambio implementado se llama `gestion-biblioteca`.

## Requisitos

- Windows con MinGW-w64 (probado con gcc 14.2.0 y `mingw32-make`).
- Consola de 80x25 o superior; se recomienda una fuente de ancho fijo.
- Solo se usan la biblioteca estándar de C11, `conio.h` y `windows.h`.
- No se requieren librerías externas ni ncurses.

## Compilación

MinGW debe estar en el `PATH`. En PowerShell:

```powershell
$env:Path = "C:\Program Files\CodeBlocks\MinGW\bin;$env:Path"
mingw32-make all
```

En `cmd.exe`:

```bat
set PATH=C:\Program Files\CodeBlocks\MinGW\bin;%PATH%
mingw32-make all
```

El ejecutable se genera en la raíz del proyecto como `biblioteca.exe`.

## Ejecución

```powershell
.\biblioteca.exe
```

El programa busca `biblioteca.json` en el directorio de trabajo actual. Si el archivo no existe, arranca con las listas vacías y lo crea en el primer cambio. Si el archivo existe pero está dañado o es incoherente, muestra el error, no permite continuar y **no lo sobrescribe**.

## Pruebas

```powershell
mingw32-make test
```

La suite ejecuta 106 pruebas de fechas, validación, datos, préstamos, JSON y memoria dinámica. El detalle y los resultados reales están en `PRUEBAS.md`.

> Nota de entorno: en este equipo Windows tiene Smart App Control en modo enforcement y bloquea la ejecución de ejecutables recién compilados que no tienen reputación. El proyecto compila sin advertencias y la suite pasó 106/106 antes de que esa política bloqueara los binarios nuevos. En un equipo sin esa restricción, el comando anterior funciona con normalidad.

## Limpieza

```powershell
mingw32-make clean
```

Elimina `biblioteca.exe`, `pruebas.exe`, los archivos temporales de prueba y los objetos de `src/`.

## Uso de la interfaz

### Menú principal

| Tecla | Acción |
| --- | --- |
| `1` | Libros |
| `2` | Estudiantes |
| `3` | Empleados |
| `4` | Préstamos y devoluciones |
| `0` | Salir y liberar toda la memoria |

### Listas de libros, estudiantes y empleados

| Tecla | Acción |
| --- | --- |
| `A` | Agregar un registro |
| `M` | Modificar un registro (pide la clave primaria) |
| `E` | Eliminar un registro (pide la clave y confirma con `S`/`N`) |
| `B` | Buscar por texto; `Esc` limpia la búsqueda |
| `[` | Página anterior |
| `]` | Página siguiente |
| `0` | Volver al menú principal |

Cada página muestra hasta 12 filas. Las claves primarias (ISBN, matrícula y código) no se pueden editar en el formulario de modificación.

### Formularios

- `Enter` pasa al siguiente campo.
- `Esc` cancela el formulario sin guardar.
- Al terminar los campos se pide confirmación: `S` guarda, `N` cancela.
- Los mensajes de validación aparecen en la línea `Mensaje de error (si hay):`.
- Cada cambio exitoso se guarda de inmediato en `biblioteca.json`.

### Préstamos y devoluciones

| Tecla | Acción |
| --- | --- |
| `N` | Nuevo préstamo |
| `D` | Devolver un préstamo por identificador |
| `V` | Alternar entre ver todos y ver solo los vencidos |
| `[` / `]` | Paginar la lista |
| `0` | Volver al menú principal |

El formulario de préstamo pide matrícula, ISBN y código del empleado. Las fechas se calculan automáticamente: la fecha de préstamo es la fecha actual y la fecha límite se obtiene sumando 7 días, con manejo correcto de años bisiestos. Al devolver, se informan los días de atraso si la fecha límite ya pasó.

### Convenciones de la lista de préstamos

- Estados: `Activo`, `Vencido` y `Devuelto`.
- Si un libro o estudiante histórico fue eliminado después de devolver su préstamo, la lista muestra su clave seguida de `*` y la leyenda `* eliminado`.
- El identificador de cada préstamo es único y no se reutiliza.

## Reglas del negocio

- No se presta un libro sin ejemplares disponibles.
- No se presta a un estudiante que tenga un préstamo vencido sin devolver.
- No se puede eliminar un libro, estudiante o empleado mientras tenga un préstamo activo.
- El plazo de préstamo es de 7 días.
- Las fechas se validan con calendario propio, incluyendo años bisiestos.
- Se validan campos obligatorios, longitudes, ISBN, teléfonos, números enteros y claves duplicadas.
- No se incluyen multas, reservas ni renovaciones.

## Persistencia

El archivo `biblioteca.json` contiene:

```json
{
  "version": 1,
  "siguiente_id": 1,
  "libros": [],
  "estudiantes": [],
  "empleados": [],
  "prestamos": []
}
```

Detalles de implementación:

- Escritura con un lector y un escritor propios (sin librerías JSON externas).
- Fechas en formato ISO `AAAA-MM-DD`; devolución pendiente como `null`.
- Guardado atómico mediante archivo temporal y `MoveFileExA`.
- Carga en una `Biblioteca` temporal; solo se acepta si pasa todas las validaciones.
- Validación de versión, claves únicas, referencias, disponibilidad coherente y campos desconocidos.
- Si el archivo está dañado, el programa lo informa y termina sin modificarlo.

## Estructura del proyecto

| Archivo | Contenido |
| --- | --- |
| `src/main.c` | Arranque, carga del JSON y liberación final |
| `src/modelo.h/.c` | Structs, listas dinámicas y estado `Biblioteca` |
| `src/memoria.h/.c` | Envoltorios de memoria y contador de bloques para pruebas |
| `src/libros.h/.c` | Alta, modificación, eliminación, búsqueda y disponibilidad |
| `src/estudiantes.h/.c` | Alta, modificación, eliminación y búsqueda |
| `src/empleados.h/.c` | Alta, modificación, eliminación y búsqueda |
| `src/prestamos.h/.c` | Préstamos, devoluciones, estados y reglas |
| `src/fechas.h/.c` | Fecha actual, años bisiestos, suma, comparación y atrasos |
| `src/validacion.h/.c` | Validación de campos, formatos y claves |
| `src/json.h/.c` | Lector y escritor JSON, guardado atómico y validación |
| `src/tui.h/.c` | Pantallas, formularios y lectura de teclado |
| `src/pruebas.c` | Suite de 106 pruebas automáticas |
| `Makefile` | Objetivos `all`, `test` y `clean` |
| `PRUEBAS.md` | Estrategia, tablas de casos y resultados reales |

## OpenSpec

El cambio está documentado en `openspec/changes/gestion-biblioteca/`:

```powershell
openspec validate gestion-biblioteca --strict
openspec status --change gestion-biblioteca
```

Cuando el cambio se archiva, las especificaciones pasan a `openspec/specs/`:

```powershell
openspec archive gestion-biblioteca -y
openspec validate --specs --strict
```

## Notas didácticas

- Cada texto se reserva con `malloc` del tamaño exacto mediante `duplicar_texto()`.
- Cada lista crece con `realloc` duplicando su capacidad; no hay límites fijos de registros.
- Al eliminar se liberan los textos y se compacta la lista con `memmove`.
- Al salir se liberan todas las listas; la suite comprueba que el contador de bloques vuelva a cero.
- Los módulos de datos y reglas no imprimen en pantalla, lo que permite probarlos sin abrir la TUI.
- La interfaz imprime solo ASCII (sin tildes ni ñ); los datos se guardan en UTF-8.

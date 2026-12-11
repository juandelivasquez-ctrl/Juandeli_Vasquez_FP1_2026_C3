# persistencia-json Specification

## Purpose

Define cómo el sistema guarda y recupera todo su estado en un archivo JSON de texto plano, con escritura atómica, validación al abrir y protección de los datos ante archivos dañados.

## Requirements

### Requirement: Esquema JSON versionado

El sistema SHALL guardar en `biblioteca.json` un objeto con la versión del formato, el siguiente identificador de préstamo y los arreglos de libros, estudiantes, empleados y préstamos. Las fechas SHALL escribirse como texto AAAA-MM-DD y la devolución pendiente SHALL escribirse como `null`.

#### Scenario: Guardado del estado completo
- **WHEN** el usuario agrega un libro y el sistema guarda
- **THEN** el archivo contiene las cuatro colecciones y la versión del formato, aunque algunas estén vacías

#### Scenario: Préstamo sin devolver
- **WHEN** se guarda un préstamo activo
- **THEN** su campo de devolución se escribe como `null`

#### Scenario: Préstamo devuelto
- **WHEN** se guarda un préstamo devuelto
- **THEN** su campo de devolución contiene la fecha AAAA-MM-DD de la devolución

### Requirement: Guardado después de cada cambio

El sistema SHALL escribir el archivo después de cada alta, modificación, eliminación, préstamo o devolución exitosa. La escritura SHALL realizarse primero en un archivo temporal y luego reemplazar el archivo definitivo.

#### Scenario: Guardado inmediato
- **WHEN** el usuario modifica un estudiante y confirma
- **THEN** el archivo JSON se actualiza antes de volver a la lista

#### Scenario: Error de escritura
- **WHEN** no se puede escribir el archivo temporal o reemplazar el definitivo
- **THEN** el sistema muestra un mensaje de error y conserva los datos en memoria sin afirmar que guardó

### Requirement: Carga validada del archivo

El sistema SHALL validar la sintaxis y los datos del archivo al abrirlo. Si el archivo no existe SHALL iniciar con colecciones vacías; si está dañado SHALL avisar, esperar una tecla y terminar sin sobrescribirlo.

#### Scenario: Archivo inexistente
- **WHEN** el programa arranca y no existe `biblioteca.json`
- **THEN** inicia con las colecciones vacías y crea el archivo en el primer guardado

#### Scenario: Archivo dañado
- **WHEN** el archivo tiene JSON inválido, un tipo incorrecto o un campo obligatorio faltante
- **THEN** el sistema informa el problema y termina sin modificar el archivo

#### Scenario: Archivo válido
- **WHEN** el archivo cumple el esquema y las reglas
- **THEN** el sistema carga todos los registros y continúa al menú principal

### Requirement: Integridad de los datos cargados

El sistema SHALL rechazar un archivo con claves duplicadas, identificadores de préstamo repetidos, fechas inválidas, ejemplares disponibles fuera de rango o préstamos activos que referencien libros, estudiantes o empleados inexistentes. La disponibilidad guardada SHALL coincidir con el total menos los préstamos activos.

#### Scenario: ISBN duplicado en el archivo
- **WHEN** el archivo contiene dos libros con el mismo ISBN
- **THEN** el sistema rechaza la carga e informa el problema

#### Scenario: Disponibilidad incoherente
- **WHEN** un libro declara más ejemplares disponibles que el total o no coincide con sus préstamos activos
- **THEN** el sistema rechaza la carga e informa el problema

#### Scenario: Préstamo activo con referencia inexistente
- **WHEN** un préstamo sin devolver referencia una matrícula, ISBN o código que no existe
- **THEN** el sistema rechaza la carga e informa la referencia faltante

### Requirement: Texto UTF-8 con escapes válidos

El sistema SHALL leer y escribir el archivo como UTF-8 y SHALL escapar comillas, barras invertidas y caracteres de control al escribir. Al leer SHALL aceptar los escapes básicos de JSON y las secuencias `\uXXXX`.

#### Scenario: Título con comillas
- **WHEN** el usuario registra un título que contiene una comilla doble
- **THEN** el archivo guarda la comilla escapada y al volver a cargarlo el título se conserva igual

#### Scenario: Texto con acentos
- **WHEN** el usuario registra un nombre con acentos y el archivo se vuelve a cargar
- **THEN** el nombre se muestra y se guarda sin pérdida de caracteres

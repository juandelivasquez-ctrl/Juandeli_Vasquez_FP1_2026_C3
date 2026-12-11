# estudiantes Specification

## Purpose

Define el registro de estudiantes de la biblioteca, sus datos de contacto y las reglas para consultarlos, modificarlos o eliminarlos sin afectar los préstamos activos.

## Requirements

### Requirement: Registro de estudiantes con matrícula única

El sistema SHALL permitir registrar un estudiante con matrícula, nombre, carrera y teléfono. La matrícula SHALL ser única y los campos SHALL cumplir las reglas de validación.

#### Scenario: Alta de un estudiante válido
- **WHEN** el usuario ingresa una matrícula nueva, nombre, carrera y teléfono válidos
- **THEN** el sistema agrega el estudiante y guarda el archivo JSON

#### Scenario: Matrícula duplicada
- **WHEN** el usuario intenta registrar una matrícula que ya existe
- **THEN** el sistema muestra un error, no agrega el estudiante y conserva los datos anteriores

#### Scenario: Datos inválidos
- **WHEN** el usuario deja la matrícula, el nombre o la carrera vacíos, o escribe un teléfono inválido
- **THEN** el sistema muestra el error correspondiente y no registra el estudiante

### Requirement: Edición de estudiantes sin alterar su clave

El sistema SHALL permitir modificar nombre, carrera y teléfono de un estudiante existente. La matrícula SHALL mostrarse como clave no editable para no romper los préstamos que la referencian.

#### Scenario: Modificación válida
- **WHEN** el usuario cambia el teléfono de un estudiante existente por uno válido
- **THEN** el sistema actualiza el dato y guarda el JSON

#### Scenario: Clave no editable
- **WHEN** el usuario abre el formulario de modificación de un estudiante
- **THEN** el sistema muestra la matrícula pero no permite cambiarla

### Requirement: Eliminación protegida de estudiantes

El sistema SHALL impedir eliminar un estudiante que tenga préstamos activos. Si no tiene préstamos activos, SHALL eliminarlo y liberar sus textos. Los préstamos históricos SHALL conservar la matrícula del estudiante.

#### Scenario: Estudiante con préstamo activo
- **WHEN** el usuario intenta eliminar un estudiante con al menos un préstamo sin devolver
- **THEN** el sistema bloquea la eliminación e indica el préstamo que lo impide

#### Scenario: Estudiante sin préstamos activos
- **WHEN** el usuario confirma la eliminación de un estudiante sin préstamos activos
- **THEN** el sistema elimina el estudiante, libera su memoria y guarda el JSON

### Requirement: Listado y búsqueda de estudiantes

El sistema SHALL mostrar los estudiantes con matrícula, nombre, carrera y teléfono. SHALL permitir buscar por matrícula o por nombre sin distinguir mayúsculas y SHALL paginar la lista cuando no quepa en pantalla.

#### Scenario: Listado de estudiantes
- **WHEN** el usuario abre la pantalla de estudiantes
- **THEN** el sistema muestra una fila por estudiante con sus datos

#### Scenario: Búsqueda por nombre
- **WHEN** el usuario escribe parte de un nombre en la búsqueda
- **THEN** el sistema muestra solo los estudiantes cuya matrícula o nombre coincidan

#### Scenario: Lista paginada
- **WHEN** hay más filas de las que caben en la pantalla
- **THEN** el sistema muestra la primera página y permite avanzar con ] y retroceder con [

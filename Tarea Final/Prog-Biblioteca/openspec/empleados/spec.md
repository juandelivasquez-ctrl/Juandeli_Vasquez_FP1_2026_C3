# empleados Specification

## Purpose

Define el registro de empleados de la biblioteca, sus datos laborales y las reglas para consultarlos, modificarlos o eliminarlos sin afectar los préstamos activos que atendieron.

## Requirements

### Requirement: Registro de empleados con código único

El sistema SHALL permitir registrar un empleado con código, nombre, cargo y teléfono. El código SHALL ser único y los campos SHALL cumplir las reglas de validación.

#### Scenario: Alta de un empleado válido
- **WHEN** el usuario ingresa un código nuevo, nombre, cargo y teléfono válidos
- **THEN** el sistema agrega el empleado y guarda el archivo JSON

#### Scenario: Código duplicado
- **WHEN** el usuario intenta registrar un código que ya existe
- **THEN** el sistema muestra un error, no agrega el empleado y conserva los datos anteriores

#### Scenario: Datos inválidos
- **WHEN** el usuario deja el código, el nombre o el cargo vacíos, o escribe un teléfono inválido
- **THEN** el sistema muestra el error correspondiente y no registra el empleado

### Requirement: Edición de empleados sin alterar su clave

El sistema SHALL permitir modificar nombre, cargo y teléfono de un empleado existente. El código SHALL mostrarse como clave no editable para no romper los préstamos que lo referencian.

#### Scenario: Modificación válida
- **WHEN** el usuario cambia el cargo de un empleado existente por uno válido
- **THEN** el sistema actualiza el dato y guarda el JSON

#### Scenario: Clave no editable
- **WHEN** el usuario abre el formulario de modificación de un empleado
- **THEN** el sistema muestra el código pero no permite cambiarlo

### Requirement: Eliminación protegida de empleados

El sistema SHALL impedir eliminar un empleado que tenga préstamos activos. Si no tiene préstamos activos, SHALL eliminarlo y liberar sus textos. Los préstamos históricos SHALL conservar el código del empleado.

#### Scenario: Empleado con préstamo activo
- **WHEN** el usuario intenta eliminar un empleado con al menos un préstamo sin devolver
- **THEN** el sistema bloquea la eliminación e indica el préstamo que lo impide

#### Scenario: Empleado sin préstamos activos
- **WHEN** el usuario confirma la eliminación de un empleado sin préstamos activos
- **THEN** el sistema elimina el empleado, libera su memoria y guarda el JSON

### Requirement: Listado y búsqueda de empleados

El sistema SHALL mostrar los empleados con código, nombre, cargo y teléfono. SHALL permitir buscar por código o por nombre sin distinguir mayúsculas y SHALL paginar la lista cuando no quepa en pantalla.

#### Scenario: Listado de empleados
- **WHEN** el usuario abre la pantalla de empleados
- **THEN** el sistema muestra una fila por empleado con sus datos

#### Scenario: Búsqueda por nombre
- **WHEN** el usuario escribe parte de un nombre en la búsqueda
- **THEN** el sistema muestra solo los empleados cuyo código o nombre coincidan

#### Scenario: Lista paginada
- **WHEN** hay más filas de las que caben en la pantalla
- **THEN** el sistema muestra la primera página y permite avanzar con ] y retroceder con [

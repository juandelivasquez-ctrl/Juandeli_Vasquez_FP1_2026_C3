# prestamos Specification

## Purpose

Define el ciclo de vida de los préstamos de libros, desde su creación hasta su devolución, incluyendo el plazo de siete días, los estados y las reglas que protegen la disponibilidad del catálogo.

## Requirements

### Requirement: Alta de préstamos validada

El sistema SHALL crear un préstamo solo si el estudiante, el libro y el empleado existen, el libro tiene al menos un ejemplar disponible y el estudiante no tiene un préstamo vencido sin devolver.

#### Scenario: Préstamo válido
- **WHEN** el usuario ingresa una matrícula, un ISBN y un código de empleado existentes, con ejemplares disponibles y sin morosidad
- **THEN** el sistema registra el préstamo, actualiza la disponibilidad y guarda el JSON

#### Scenario: Libro sin ejemplares disponibles
- **WHEN** el usuario intenta prestar un libro cuyo contador de disponibles es cero
- **THEN** el sistema rechaza el préstamo e indica que no hay ejemplares disponibles

#### Scenario: Estudiante con préstamo vencido
- **WHEN** el usuario intenta prestar un libro a un estudiante que tiene un préstamo vencido sin devolver
- **THEN** el sistema rechaza el préstamo e indica la morosidad

#### Scenario: Referencia inexistente
- **WHEN** el usuario ingresa una matrícula, un ISBN o un código de empleado que no existe
- **THEN** el sistema rechaza el préstamo e indica cuál referencia falta

### Requirement: Registro automático de fechas e identificador

El sistema SHALL asignar un identificador único a cada préstamo, usar la fecha actual como fecha de préstamo, calcular la fecha límite sumando siete días y guardar el código del empleado que atendió la operación.

#### Scenario: Fechas automáticas
- **WHEN** se registra un préstamo el 2026-12-01
- **THEN** el sistema guarda 2026-12-01 como fecha de préstamo y 2026-12-08 como fecha límite

#### Scenario: Identificador único
- **WHEN** se registran varios préstamos en la misma sesión
- **THEN** cada préstamo recibe un identificador distinto y el siguiente identificador no se reutiliza

#### Scenario: Empleado registrado
- **WHEN** el usuario registra un préstamo con el código de empleado E01
- **THEN** el préstamo conserva E01 como el empleado que atendió la operación

### Requirement: Devolución de préstamos

El sistema SHALL permitir devolver un préstamo activo o vencido indicando su identificador. Al devolverlo, SHALL registrar la fecha actual, aumentar en uno los ejemplares disponibles del libro y mostrar los días de atraso cuando la fecha límite ya pasó.

#### Scenario: Devolución a tiempo
- **WHEN** el usuario devuelve un préstamo cuya fecha límite no ha pasado
- **THEN** el sistema lo marca como devuelto, repone el ejemplar e informa que no hay atraso

#### Scenario: Devolución con atraso
- **WHEN** el usuario devuelve un préstamo cuya fecha límite ya pasó
- **THEN** el sistema lo marca como devuelto, repone el ejemplar e informa los días de atraso

#### Scenario: Devolución inválida
- **WHEN** el usuario indica un identificador inexistente o de un préstamo ya devuelto
- **THEN** el sistema muestra un error y no modifica los datos

### Requirement: Estados de los préstamos

El sistema SHALL clasificar cada préstamo como activo, vencido o devuelto. Un préstamo sin devolución SHALL estar activo mientras la fecha actual no supere la fecha límite y vencido cuando la supere.

#### Scenario: Préstamo activo
- **WHEN** la fecha actual es anterior o igual a la fecha límite y no hay devolución registrada
- **THEN** el sistema muestra el estado activo

#### Scenario: Préstamo vencido
- **WHEN** la fecha actual es posterior a la fecha límite y no hay devolución registrada
- **THEN** el sistema muestra el estado vencido

#### Scenario: Préstamo devuelto
- **WHEN** el préstamo tiene una fecha de devolución registrada
- **THEN** el sistema muestra el estado devuelto sin importar la fecha límite

### Requirement: Consulta y filtro de préstamos

El sistema SHALL listar los préstamos con identificador, estudiante, libro, fechas y estado. SHALL permitir alternar un filtro para ver solo los vencidos y SHALL paginar la lista cuando no quepa en pantalla.

#### Scenario: Listado de préstamos
- **WHEN** el usuario abre la pantalla de préstamos
- **THEN** el sistema muestra una fila por préstamo con sus datos y estado

#### Scenario: Filtro de vencidos
- **WHEN** el usuario activa la tecla de ver vencidos
- **THEN** el sistema muestra solo los préstamos sin devolver cuya fecha límite ya pasó

#### Scenario: Lista paginada
- **WHEN** hay más filas de las que caben en la pantalla
- **THEN** el sistema muestra la primera página y permite avanzar con ] y retroceder con [

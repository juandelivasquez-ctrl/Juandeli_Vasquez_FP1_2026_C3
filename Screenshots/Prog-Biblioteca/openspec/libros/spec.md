# libros Specification

## Purpose

Define el catálogo de libros de la biblioteca, sus datos, la disponibilidad de ejemplares y las reglas para modificarlos o eliminarlos sin romper los préstamos.

## Requirements

### Requirement: Registro de libros con ISBN único

El sistema SHALL permitir registrar un libro con ISBN, título, autor y cantidad de ejemplares. El ISBN SHALL ser único y los campos SHALL cumplir las reglas de validación.

#### Scenario: Alta de un libro válido
- **WHEN** el usuario ingresa un ISBN nuevo, título, autor y 5 ejemplares
- **THEN** el sistema agrega el libro con 5 ejemplares disponibles y guarda el archivo JSON

#### Scenario: ISBN duplicado
- **WHEN** el usuario intenta registrar un ISBN que ya existe
- **THEN** el sistema muestra un error, no agrega el libro y conserva los datos anteriores

#### Scenario: Datos inválidos
- **WHEN** el usuario deja un campo obligatorio vacío o indica cero ejemplares
- **THEN** el sistema muestra el error correspondiente y no registra el libro

### Requirement: Edición de libros sin alterar su clave

El sistema SHALL permitir modificar título, autor y ejemplares de un libro existente. El ISBN SHALL mostrarse como clave no editable. Si cambia el total de ejemplares, el sistema SHALL conservar los ejemplares prestados y recalcular los disponibles.

#### Scenario: Modificación válida
- **WHEN** el usuario cambia el título y aumenta los ejemplares de un libro sin préstamos activos
- **THEN** el sistema actualiza el libro, ajusta los disponibles y guarda el JSON

#### Scenario: Total menor que los prestados
- **WHEN** el usuario intenta fijar un total menor que la cantidad de ejemplares actualmente prestados
- **THEN** el sistema rechaza el cambio y explica el motivo

### Requirement: Eliminación protegida de libros

El sistema SHALL impedir eliminar un libro que tenga préstamos activos. Si no tiene préstamos activos, SHALL eliminarlo y liberar sus textos. Los préstamos históricos SHALL conservar la clave del libro.

#### Scenario: Libro con préstamo activo
- **WHEN** el usuario intenta eliminar un libro con al menos un préstamo sin devolver
- **THEN** el sistema bloquea la eliminación e indica el préstamo que lo impide

#### Scenario: Libro sin préstamos activos
- **WHEN** el usuario confirma la eliminación de un libro sin préstamos activos
- **THEN** el sistema elimina el libro, libera su memoria y guarda el JSON

### Requirement: Listado y búsqueda de libros

El sistema SHALL mostrar los libros con ISBN, título, autor y la relación disponibles/total. SHALL permitir buscar por ISBN o por título sin distinguir mayúsculas y SHALL paginar la lista cuando no quepa en pantalla.

#### Scenario: Listado con disponibilidad
- **WHEN** el usuario abre la pantalla de libros
- **THEN** el sistema muestra una fila por libro con sus ejemplares disponibles y totales

#### Scenario: Búsqueda por título
- **WHEN** el usuario escribe parte de un título en la búsqueda
- **THEN** el sistema muestra solo los libros cuyo ISBN o título coincidan

#### Scenario: Lista paginada
- **WHEN** hay más filas de las que caben en la pantalla
- **THEN** el sistema muestra la primera página y permite avanzar con ] y retroceder con [

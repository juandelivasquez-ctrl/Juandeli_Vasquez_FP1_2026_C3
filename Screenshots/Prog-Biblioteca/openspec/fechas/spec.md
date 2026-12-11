# fechas Specification

## Purpose

Define el manejo de fechas del sistema: obtención de la fecha actual, validación del calendario, suma de días con años bisiestos, comparación y cálculo de días de atraso.

## Requirements

### Requirement: Fecha actual del sistema

El sistema SHALL obtener la fecha local del equipo y mostrarla en formato AAAA-MM-DD en el encabezado de todas las pantallas y en los registros de préstamo y devolución.

#### Scenario: Encabezado con fecha
- **WHEN** el usuario abre cualquier pantalla
- **THEN** el encabezado muestra la fecha local actual en formato AAAA-MM-DD

#### Scenario: Fecha de devolución
- **WHEN** el usuario devuelve un préstamo
- **THEN** el sistema guarda como fecha de devolución la fecha local del día

### Requirement: Validación de fechas del calendario

El sistema SHALL aceptar solo fechas con año, mes y día válidos, considerando la cantidad real de días de cada mes y los años bisiestos.

#### Scenario: Fecha del 29 de febrero válida
- **WHEN** se valida el 29 de febrero de 2024
- **THEN** el sistema acepta la fecha porque 2024 es bisiesto

#### Scenario: Fecha inexistente
- **WHEN** se valida el 29 de febrero de 2023 o el 31 de abril de 2026
- **THEN** el sistema rechaza la fecha por no existir en el calendario

#### Scenario: Mes o día fuera de rango
- **WHEN** se valida una fecha con mes 13 o día 0
- **THEN** el sistema rechaza la fecha

### Requirement: Suma de días con años bisiestos

El sistema SHALL sumar días a una fecha avanzando correctamente por el final de mes y de año, y SHALL tratar como bisiestos los años divisibles por 4, salvo los divisibles por 100 que no sean divisibles por 400.

#### Scenario: Fin de febrero en año bisiesto
- **WHEN** se suman 1 día al 2024-02-28
- **THEN** el resultado es 2024-02-29

#### Scenario: Fin de febrero en año no bisiesto
- **WHEN** se suman 1 día al 2023-02-28
- **THEN** el resultado es 2023-03-01

#### Scenario: Cambio de año
- **WHEN** se suman 7 días al 2024-12-31
- **THEN** el resultado es 2025-01-07

#### Scenario: Año secular no bisiesto
- **WHEN** se suman 1 día al 1900-02-28
- **THEN** el resultado es 1900-03-01

### Requirement: Comparación y días de atraso

El sistema SHALL comparar dos fechas cronológicamente y SHALL calcular cuántos días han pasado entre una fecha límite y la fecha actual para informar los atrasos.

#### Scenario: Fechas iguales
- **WHEN** se comparan el 2026-12-08 y el 2026-12-08
- **THEN** el sistema indica que son iguales

#### Scenario: Fecha posterior
- **WHEN** se comparan el 2026-12-09 y el 2026-12-08
- **THEN** el sistema indica que la primera fecha es posterior

#### Scenario: Días de atraso
- **WHEN** la fecha límite fue el 2026-12-01 y la devolución ocurre el 2026-12-05
- **THEN** el sistema informa 4 días de atraso

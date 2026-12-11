# validacion Specification

## Purpose

Define las reglas de validación que protegen la entrada de datos y la consistencia de las claves en todas las pantallas del sistema.

## Requirements

### Requirement: Campos obligatorios y longitudes

El sistema SHALL rechazar campos obligatorios vacíos o compuestos solo por espacios. Los textos SHALL recortarse antes de guardarse y SHALL respetar las longitudes máximas definidas para cada campo.

#### Scenario: Campo vacío
- **WHEN** el usuario confirma un formulario con el título de un libro vacío o solo con espacios
- **THEN** el sistema muestra un error y no guarda el registro

#### Scenario: Texto demasiado largo
- **WHEN** el usuario escribe un nombre que supera la longitud máxima permitida
- **THEN** el sistema rechaza la entrada e indica el límite

#### Scenario: Texto con espacios internos
- **WHEN** el usuario ingresa un título como "Cien años de soledad"
- **THEN** el sistema conserva los espacios internos y recorta solo los extremos

### Requirement: Validación de ISBN

El sistema SHALL aceptar ISBN de 10 o 13 dígitos. En un ISBN de 10 SHALL permitir la letra X como último carácter. No SHALL aceptar letras en otras posiciones, guiones ni espacios.

#### Scenario: ISBN de 10 dígitos
- **WHEN** el usuario ingresa 0123456789
- **THEN** el sistema acepta el ISBN

#### Scenario: ISBN de 13 dígitos
- **WHEN** el usuario ingresa 9780306406157
- **THEN** el sistema acepta el ISBN

#### Scenario: ISBN con formato inválido
- **WHEN** el usuario ingresa 12345, 012345678X9 o un ISBN con guiones
- **THEN** el sistema rechaza la entrada e indica el formato esperado

### Requirement: Validación de teléfonos

El sistema SHALL aceptar teléfonos de 7 a 15 dígitos, permitiendo los separadores espacio, guion, paréntesis y el signo más. Los separadores no SHALL contar como dígitos.

#### Scenario: Teléfono válido
- **WHEN** el usuario ingresa 809-555-1234
- **THEN** el sistema acepta el teléfono y lo guarda tal como se escribió

#### Scenario: Teléfono con muy pocos dígitos
- **WHEN** el usuario ingresa 12345
- **THEN** el sistema rechaza el teléfono e indica el rango permitido

#### Scenario: Carácter no permitido
- **WHEN** el usuario ingresa un teléfono con letras
- **THEN** el sistema rechaza el teléfono

### Requirement: Validación de números enteros

El sistema SHALL aceptar solo números enteros positivos en los campos numéricos. La cantidad de ejemplares SHALL estar entre 1 y 9999 y no SHALL aceptar signos, decimales ni texto.

#### Scenario: Ejemplares válidos
- **WHEN** el usuario ingresa 5 en el campo de ejemplares
- **THEN** el sistema acepta el valor

#### Scenario: Ejemplares inválidos
- **WHEN** el usuario ingresa 0, -3, 2.5 o "cinco"
- **THEN** el sistema rechaza el valor e indica que debe ser un entero entre 1 y 9999

### Requirement: Unicidad de claves

El sistema SHALL rechazar un ISBN, una matrícula o un código de empleado que ya exista en su colección correspondiente.

#### Scenario: ISBN repetido
- **WHEN** el usuario intenta agregar un libro con un ISBN ya registrado
- **THEN** el sistema rechaza el alta e indica que la clave está duplicada

#### Scenario: Matrícula repetida
- **WHEN** el usuario intenta agregar un estudiante con una matrícula ya registrada
- **THEN** el sistema rechaza el alta e indica que la clave está duplicada

#### Scenario: Código de empleado repetido
- **WHEN** el usuario intenta agregar un empleado con un código ya registrado
- **THEN** el sistema rechaza el alta e indica que la clave está duplicada

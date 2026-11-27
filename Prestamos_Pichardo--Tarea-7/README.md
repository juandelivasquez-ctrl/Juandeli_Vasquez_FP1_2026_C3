# Prestamos Pichardo

Programa de terminal para gestionar prestamos de vehiculos. Escrito en C11,
sin bibliotecas externas y con persistencia en un archivo JSON de texto plano.

## Requisitos

- Compilador GCC con soporte para C11 (`gcc -std=c11`).
- `make` (opcional; tambien se puede compilar a mano).
- No se necesita `-lm`: la potencia se calcula con multiplicaciones.

## Compilacion

Con make:

```
make all
```

Sin make:

```
gcc -std=c11 -Wall -Wextra -o prestamos.exe src/main.c src/clientes.c src/prestamos.c src/reportes.c src/datos.c src/util.c
```

Para borrar los objetos y el ejecutable:

```
make clean
```

Si usas `cmd.exe` con `mingw32-make`, el clean puede necesitar:

```
mingw32-make RM="del /Q" clean
```

## Ejecucion

```
.\prestamos.exe
```

En Linux o Git Bash: `./prestamos.exe`.

Al abrir el programa se lee `datos.json` de la carpeta actual. Si no existe,
se crea vacio. Los cambios se guardan en el mismo archivo despues de cada
operacion (crear, modificar, borrar o registrar pago).

## Menu

- Clientes: crear, modificar y borrar (borrado logico: queda marcado en el JSON).
- Prestamos: crear con vehiculo, valor/precio, avance, meses y tasa anual.
- Pagos: registrar pagos reales en orden de cuota.
- Reportes: listar clientes, ver prestamos por cliente y ver pagos y saldos.

## Formula de amortizacion (metodo frances, cuota fija)

```
C = valor - avance                 capital financiado
i = (tasa_anual / 100) / 12        tasa mensual
n = meses

si i > 0:  cuota M = C * i / (1 - (1 + i)^(-n))
si i = 0:  cuota M = C / n
```

Cada mes: `interes = saldo * i`, `capital = cuota - interes`,
`saldo = saldo - capital`. La cuota no cambia; cambia la parte que va a
intereses y la que va a capital.

Al registrar un pago se usa el saldo real vigente: `interes = saldo * i`,
`capital = pago - interes`, `saldo = saldo - capital`. El pago debe cubrir los
intereses y no puede superar lo pendiente.

## Limites y validacion

- Hasta 100 clientes, 100 prestamos y 360 pagos por prestamo.
- Se valida texto en lugar de numeros, negativos, lineas muy largas, texto
  vacio y rangos: meses 1..360, valor mayor que cero, avance menor que el
  valor y tasa anual 0..100.
- Todo el codigo y todos los mensajes usan solo caracteres ASCII, para evitar
  simbolos raros en la consola de Windows.

# 🕹️ so-long

Pequeño juego 2D hecho con MiniLibX (la versión OpenGL de macOS, incluida en `lib/`). Sirve para trabajar con texturas, sprites y lo básico de la jugabilidad: leer un mapa, validarlo, dibujarlo y reaccionar al teclado.

## 📜 Descripción del Proyecto

El objetivo es que el gato recoja **todos** los coleccionables del mapa y llegue a la salida. Mientras quede alguno por recoger, la salida está bloqueada. Al ganar se muestra por la salida estándar el total de movimientos.

## 🚀 Cómo Ejecutar el Proyecto

1. Clonar el repositorio.
    ```sh
    git clone https://github.com/MiguelTolino/so-long.git
    ```
2. Entrar en el directorio del proyecto.
    ```sh
    cd so-long
    ```
3. Compilar.
    ```sh
    make
    ```
4. Ejecutar el juego con un mapa. **Hazlo desde la raíz del repositorio**, porque los sprites se cargan con rutas relativas (`sprites/xpm/…`).
    ```sh
    ./so_long maps/valid/map.ber
    ```

## 🎮 Controles del Juego

| Tecla | Acción |
| --- | --- |
| **W** / **↑** | Mover hacia arriba |
| **A** / **←** | Mover hacia la izquierda |
| **S** / **↓** | Mover hacia abajo |
| **D** / **→** | Mover hacia la derecha |
| **ESC** o cerrar la ventana | Salir del juego |

El contador de movimientos se ve en la esquina superior izquierda de la ventana y también se imprime en la terminal.

## Bonus

```sh
make bonus
./so_long_bonus maps/bonus/valid/patrol.ber
```

La versión bonus añade los tres extras del enunciado:

- Patrullas enemigas: tocar un enemigo termina la partida con `Game over!`, tanto si se mueve el jugador como si lo alcanza una patrulla.
- Animación del jugador (tres fotogramas) y de los enemigos (cuatro fotogramas), incluso sin pulsar teclas.
- Contador de movimientos en pantalla. También se conserva la salida por terminal.

En los mapas del bonus, `N` coloca un enemigo sobre suelo. La versión obligatoria rechaza ese carácter. Los mapas normales también funcionan en `so_long_bonus`, sin enemigos y con el jugador animado.

Cada patrulla avanza una casilla cada 500 ms y da la vuelta ante paredes, salidas u otros enemigos. Patrulla horizontalmente; si nace entre dos paredes laterales, elige el eje vertical. Si está encerrada, permanece en su casilla. Puede pasar sobre coleccionables sin recogerlos ni borrarlos. Los enemigos no incrementan el contador de movimientos.

Las animaciones cambian cada 150 ms mediante `mlx_loop_hook`. El reloj usa `gettimeofday`, una función adicional utilizada exclusivamente en los archivos del bonus; permite medir intervalos reales sin depender del número de iteraciones del bucle. Al volver de una pausa larga, las patrullas avanzan una sola casilla, sin acumular movimientos pendientes.

Hay mapas de ejemplo en `maps/bonus/valid/`: patrulla horizontal, vertical, dos enemigos y un enemigo encerrado. Los errores específicos están en `maps/bonus/invalid/`.

## 🗺️ Formato de los mapas (`.ber`)

El mapa es un fichero de texto con extensión `.ber`. Cada carácter es un tile:

| Carácter | Significado |
| --- | --- |
| `1` | Pared |
| `0` | Suelo |
| `P` | Posición inicial del jugador (exactamente una) |
| `E` | Salida (exactamente una) |
| `C` | Coleccionable (al menos uno) |

Ejemplo (`maps/valid/map.ber`):

```
1111111111111
100PC0000C0C1
1000011111001
100011E000011
1111111111111
```

El mapa se rechaza con `Error` seguido de un mensaje explícito (por stderr y con código de salida 1) si:

- el fichero no existe, no se puede leer, está vacío o no termina en `.ber`;
- tiene una línea vacía en medio o al principio (las líneas vacías **al final** se toleran);
- no es rectangular o contiene un carácter distinto de `01CEP`;
- no está rodeado por paredes;
- no tiene exactamente un `P` y un `E`, o no tiene ningún `C`;
- hay algún `C` o la `E` que no se pueda alcanzar desde `P`. La salida bloquea el paso hasta recoger todo, así que un coleccionable que solo se alcanza *atravesando* la salida tampoco cuenta como alcanzable;
- es demasiado grande para dibujarse con tiles de al menos 8 px (ver abajo).

### Tamaño de los mapas

Los tiles miden 50 px. Si el mapa no cabe en `1900×1000` px, el juego reduce el tamaño del tile para que quepa entero (por ejemplo `maps/valid/island.ber`, de 50×30 tiles, se dibuja con tiles de 33 px). Por debajo de 8 px por tile el mapa se rechaza.

## 📷 Capturas de Pantalla

Renders del frame buffer del juego (el contador de movimientos se dibuja aparte, encima de la ventana).

![Mapa pequeño](screenshots/small_map.png)
![Mapa grande, con los tiles reducidos para que quepa](screenshots/large_map.png)

## 🧪 Tests

```sh
make test          # valida todos los mapas de maps/valid y maps/invalid y los errores de línea de comandos
LEAKS=1 make test  # además, ejecuta cada mapa bajo `leaks` (macOS)
make test-bonus    # mapas normales y bonus, lógica, teclado y cierres
LEAKS=1 make test-bonus
./tests/check_bonus --graphics  # prueba local con MiniLibX y ventana
./tests/check_bonus --graphics-loop  # comprueba el cierre desde el bucle real
```

`make test` y `make test-bonus` no abren ventanas. El primero usa `tests/check_map` para ejecutar el parseo y la validación. Para añadir un caso basta con dejar un fichero en `maps/valid/` (debe aceptarse) o en `maps/invalid/` (debe rechazarse con `Error`).

Los tests del bonus verifican además patrullas, colisiones en ambas direcciones, recogida de objetos, salida bloqueada, temporización, animación, victoria y limpieza. Ejecutan los manejadores reales de teclado, exposición y cierre con un registro de eventos simulado; esto no sustituye la prueba manual de pulsaciones en una ventana. La prueba opcional `--graphics` carga los XPM reales y comprueba que se renderizan doce combinaciones distintas de fotogramas, tanto a 50 px como a 8 px por tile; requiere una sesión gráfica de macOS y no se ejecuta en CI.

La MiniLibX incluida tiene una extensión local, `mlx_destroy_display`, para liberar su imagen interna de fuente y retirar el temporizador y el observador del bucle antes de liberar el contexto. La limpieza se usa en ambas versiones del juego.

Verificación local: `norminette src bonus`, los 99 tests de la versión obligatoria con `leaks`, los 99 tests comunes en el bonus, 51 comprobaciones de lógica y teclado, y 31 comprobaciones adicionales del bonus con `leaks` pasan. Las pruebas de lógica y renderizado también pasan con AddressSanitizer y UndefinedBehaviorSanitizer. La prueba gráfica verifica 132 comparaciones entre fotogramas y el cierre desde el bucle real termina correctamente.

Queda pendiente comprobar pulsaciones reales en la ventana: la automatización de interfaz de esta sesión no tiene permisos de macOS. El workflow de CI está actualizado, pero aún no se ha ejecutado en GitHub. En las pruebas gráficas, `leaks` sigue señalando ciclos de `NSXPCConnection` con trazas en AppIntents/LinkServices de macOS; también se reproducen al inicializar y destruir únicamente MiniLibX, sin ejecutar el juego. Los tests de mapas y lógica sí terminan con cero fugas detectadas.

Otros objetivos del Makefile: `make clean`, `make fclean`, `make re` y `make debug` (compila con `-g`).

## 🗂️ Estructura

```
src/            código del juego (cumple la Norma de 42: `norminette src`)
  main.c          punto de entrada y comprobación de argumentos
  read_file.c     lectura completa del fichero de mapa
  parse_map.c     separa líneas y comprueba que sea rectangular
  validate_map.c  paredes, elementos, tamaño de tile
  path_check.c    flood fill desde P: ¿se alcanza todo?
  game.c          inicialización gráfica
  move.c          lógica de movimiento de la versión obligatoria
  sprites.c       carga de los sprites
  draw.c          pintado de un sprite con transparencia y escalado
  render.c        pintado del mapa y del contador
  hooks.c         teclado, expose y cierre de ventana
  errors.c        error_exit: "Error\n<mensaje>" y salida limpia
  cleanup.c       liberación de memoria y recursos de la mlx
bonus/          archivos _bonus.c y _bonus.h; patrullas, animación y render
sprites/xpm/    sprites usados por el juego
sprites/        fotogramas del jugador y de los enemigos del bonus
maps/valid/     mapas jugables
maps/invalid/   mapas que deben rechazarse (uno por cada regla)
maps/bonus/     mapas válidos e inválidos específicos del bonus
tests/          verificador de mapas y script de tests
lib/            libft y MiniLibX
```

## ⚠️ Requisitos del Sistema

Este proyecto solo funciona en **macOS** con **OpenGL** (usa `lib/minilibx_opengl`).

## 🤝 Contribuciones

¡Las contribuciones son bienvenidas! Si tienes alguna idea o mejora, abre un [issue](https://github.com/MiguelTolino/so-long/issues) o envía un pull request.

---

¡Gracias por jugar so-long! 🎮

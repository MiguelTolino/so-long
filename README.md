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
```

Los tests no abren ninguna ventana: usan `tests/check_map`, que ejecuta solo el parseo y la validación. Para añadir un caso basta con dejar un fichero en `maps/valid/` (debe aceptarse) o en `maps/invalid/` (debe rechazarse con `Error`).

Otros objetivos del Makefile: `make clean`, `make fclean`, `make re` y `make debug` (compila con `-g`).

## 🗂️ Estructura

```
src/            código del juego (cumple la Norma de 42: `norminette src`)
  main.c          punto de entrada y comprobación de argumentos
  read_file.c     lectura completa del fichero de mapa
  parse_map.c     separa líneas y comprueba que sea rectangular
  validate_map.c  paredes, elementos, tamaño de tile
  path_check.c    flood fill desde P: ¿se alcanza todo?
  game.c          inicialización gráfica y lógica de movimiento
  sprites.c       carga de los sprites
  draw.c          pintado de un sprite con transparencia y escalado
  render.c        pintado del mapa y del contador
  hooks.c         teclado, expose y cierre de ventana
  errors.c        error_exit: "Error\n<mensaje>" y salida limpia
  cleanup.c       liberación de memoria y recursos de la mlx
sprites/xpm/    sprites usados por el juego
maps/valid/     mapas jugables
maps/invalid/   mapas que deben rechazarse (uno por cada regla)
tests/          verificador de mapas y script de tests
lib/            libft y MiniLibX
```

## ⚠️ Requisitos del Sistema

Este proyecto solo funciona en **macOS** con **OpenGL** (usa `lib/minilibx_opengl`).

## 🤝 Contribuciones

¡Las contribuciones son bienvenidas! Si tienes alguna idea o mejora, abre un [issue](https://github.com/MiguelTolino/so-long/issues) o envía un pull request.

---

¡Gracias por jugar so-long! 🎮

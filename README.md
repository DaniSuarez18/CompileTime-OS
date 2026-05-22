<img width="1171" height="768" alt="Gemini_Generated_Image_l85plsl85plsl85p" src="https://github.com/user-attachments/assets/724a1d9c-6a31-4534-80ca-219dee6ea044" />


# CompileTime OS 💻

**CompileTime OS** es un micro-sistema operativo educativo diseñado para la placa **Arduino Uno** utilizando una pantalla **TFT Shield de 2.4 pulgadas**.
Este proyecto integra una interfaz gráfica táctil, herramientas de monitoreo de sistema y aplicaciones de entretenimiento.

## 👥 Equipo de Desarrollo
Este proyecto fue desarrollado por estudiantes de Ingeniería en Sistemas y Computación:
* **Andrea Santana**
* **Andres Goméz**
* **Daniel Suárez**

## 🚀 Características del Sistema
El sistema cuenta con cuatro módulos principales accesibles desde el menú de inicio:
* **INFO**: Muestra los créditos del equipo de desarrollo y detalles de la compilación.
* **MONITOR**: Visualiza en tiempo real el tiempo de actividad (Uptime), la memoria RAM disponible y el tipo de CPU.
* **MATRIX**: Una animación visual inspirada en el código "cascada" de la película Matrix.
* **PONG**: Un videojuego clásico con inteligencia artificial básica, sistema de puntuación y efectos de sonido.

## 🛠️ Especificaciones Técnicas
### Conexiones de la Pantalla (Pines Shield)
Para el correcto funcionamiento del panel táctil y la pantalla, se configuraron los siguientes pines:
* **YP (Y+):** A3
* **XM (X-):** A2
* **YM (Y-):** 9
* **XP (X+):** 8

### Paleta de Colores
El diseño visual utiliza códigos de colores hexadecimales específicos para una interfaz moderna:
* **Azul:** `0x03B3`
* **Naranja:** `0xFB22`
* **Amarillo:** `0xFE40`
* **Gris:** `0x6D36`

## 📦 Requisitos
* **Hardware:** Arduino Uno, Pantalla TFT LCD Shield 2.4".
* **Librerías de Arduino:** * `MCUFRIEND_kbv`
* `Adafruit_GFX`
* `TouchScreen`

#include <MCUFRIEND_kbv.h>
#include <Adafruit_GFX.h>
#include <TouchScreen.h>

MCUFRIEND_kbv tft;

// Pines para la pantalla Shield
#define YP A3
#define XM A2
#define YM 9
#define XP 8
#define BUZZER A5

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);

// --- PALETA DE COLORES ---
#define C_GRIS      0x6D36 
#define C_BLANCO    0xE71C 
#define C_NARANJA   0xFB22 
#define C_AMARILLO  0xFE40 
#define C_AZUL      0x03B3 
#define C_NEGRO     0x0000
#define C_MATRIX    0x07E0 

const int TS_LEFT = 120, TS_RIGHT = 910, TS_TOP = 140, TS_BOTTOM = 950;

enum Pantalla { HOME, PONG, INFO, MONITOR, MATRIX };
Pantalla pantallaActual = HOME;

// Variables de Juego
int scorePlayer = 0, scoreAI = 0;
int ballX, ballY, ballDX, ballDY;
int playerY = 100, aiY = 100;
bool sonido = true;
uint16_t colorPelota = C_BLANCO;

// Variables Matrix
int matrixX[15]; 
int matrixY[15];

// --- FUNCIONES DE APOYO ---

void obtenerTouch(int &x, int &y) {
  TSPoint p = ts.getPoint();
  pinMode(XM, OUTPUT);
  pinMode(YP, OUTPUT);
  if (p.z > 10 && p.z < 1000) {
    x = map(p.x, TS_LEFT, TS_RIGHT, 0, 320);
    y = map(p.y, TS_TOP, TS_BOTTOM, 0, 240);
  } else { x = -1; y = -1; }
}

void dibujarBoton(int x, int y, int w, int h, uint16_t color, const char* texto) {
  tft.fillRect(x, y, w, h, color);
  tft.drawRect(x, y, w, h, C_BLANCO);
  tft.setTextColor(C_BLANCO);
  tft.setTextSize(2); 
  tft.setCursor(x + 15, y + (h/2) - 8);
  tft.print(texto);
}

void encabezado(const char* txt) {
  tft.fillRect(0, 0, 320, 35, C_AZUL);
  tft.setTextSize(2);
  tft.setTextColor(C_BLANCO);
  tft.setCursor(15, 10);
  tft.print(txt);
}

int freeRam() {
  extern int __heap_start, *__brkval;
  int v;
  return (int) &v - (__brkval == 0 ? (int) &__heap_start : (int) __brkval);
}

uint16_t colorAleatorio() {
  uint16_t colores[] = {C_GRIS, C_NARANJA, C_AMARILLO, C_AZUL, C_BLANCO};
  return colores[random(0, 5)];
}

void resetPelota() {
  tft.fillRect(0, 36, 320, 204, C_NEGRO); 
  ballX = 160; ballY = 120;
  ballDX = (random(0, 2) == 0) ? 5 : -5; 
  ballDY = random(2, 5) * (random(0, 2) == 0 ? 1 : -1); // Asegura ángulo inicial
}

// --- PANTALLAS ---

void pantallaHome() {
  pantallaActual = HOME;
  tft.fillScreen(C_NEGRO);
  encabezado("CompileTime OS");
  dibujarBoton(20, 50, 130, 60, C_GRIS, "  INFO");   
  dibujarBoton(170, 50, 130, 60, C_AMARILLO, " MONITOR"); 
  dibujarBoton(20, 125, 130, 60, C_NARANJA, " MATRIX"); 
  dibujarBoton(170, 125, 130, 60, C_AZUL, "  PONG");  
  tft.setTextSize(1);
  tft.setTextColor(C_GRIS);
  tft.setCursor(50, 215);
  tft.print("Devs: Andres, Andrea y Daniel - ING.");
}

void pantallaInfo() {
  pantallaActual = INFO; 
  tft.fillScreen(C_NEGRO); 
  encabezado("EQUIPO DE DESARROLLO"); 
  
  tft.setTextSize(2); 
  tft.setTextColor(C_AMARILLO);
  tft.setCursor(20, 50); tft.print("> Andres");
  tft.setCursor(20, 75); tft.print("> Andrea");
  tft.setCursor(20, 100); tft.print("> Daniel");
  
  tft.setTextSize(1); 
  tft.setTextColor(C_BLANCO);
  tft.setCursor(20, 130); tft.print("Nivel de estres: 404 Not Found.");
  tft.setCursor(20, 142); tft.print("Compilado con: Fe, esperanza y mucho Gemini.");
  tft.setCursor(20, 154); tft.print("Estado: Funciona (No sabemos por que)");
  
  dibujarBoton(110, 180, 150, 45, C_AMARILLO, " VOLVER"); 
}

// --- LÓGICA DEL PONG ---

void loopPong() {
  int tx, ty;
  obtenerTouch(tx, ty);
  
  // Mejora de control: Sensibilidad al slide horizontal/vertical
  if (tx != -1) {
    tft.fillRect(5, playerY, 10, 40, C_NEGRO);
    playerY = ty - 20; 
    playerY = constrain(playerY, 36, 198);
    tft.fillRect(5, playerY, 10, 40, C_BLANCO);
  }

  // IA - Movimiento más suave
  tft.fillRect(305, aiY, 10, 40, C_NEGRO);
  if (ballX > 100) {
    if (ballY > aiY + 20) aiY += 4;
    else if (ballY < aiY + 20) aiY -= 4;
  }
  aiY = constrain(aiY, 36, 198);
  tft.fillRect(305, aiY, 10, 40, C_NARANJA);

  // Movimiento Pelota
  tft.fillRect(ballX, ballY, 6, 6, C_NEGRO);
  ballX += ballDX; ballY += ballDY;

  // Rebote superior/inferior con corrección de bucle
  if (ballY <= 38 || ballY >= 232) {
    ballDY *= -1;
    if (abs(ballDY) < 2) ballDY = (ballDY > 0) ? 3 : -3; // Evita línea recta
  }

  // Rebote Jugador con ángulo dinámico según dónde pegue la pelota
  if (ballX <= 15 && ballY >= playerY - 5 && ballY <= playerY + 45) {
    ballDX = abs(ballDX);
    // Cambia el ángulo según el impacto en la barra para evitar bucles
    ballDY = (ballY - (playerY + 20)) / 4; 
    if (abs(ballDY) < 2) ballDY = (random(0, 2) == 0) ? 3 : -3; 
    colorPelota = colorAleatorio();
    if(sonido) tone(BUZZER, 500, 20);
  }
  
  // Rebote IA
  if (ballX >= 295 && ballY >= aiY - 5 && ballY <= aiY + 45) {
    ballDX = -abs(ballDX);
    ballDY = (ballY - (aiY + 20)) / 4;
    if (abs(ballDY) < 2) ballDY = (random(0, 2) == 0) ? 4 : -4;
    colorPelota = colorAleatorio();
    if(sonido) tone(BUZZER, 600, 20);
  }

  // Puntos
  if (ballX < 0) { scoreAI++; resetPelota(); }
  if (ballX > 320) { scorePlayer++; resetPelota(); }

  tft.fillRect(ballX, ballY, 6, 6, colorPelota);
  tft.setTextSize(2); tft.setCursor(130, 45); tft.setTextColor(C_BLANCO, C_NEGRO);
  tft.print(scorePlayer); tft.print(" - "); tft.print(scoreAI);

  if (scorePlayer >= 10 || scoreAI >= 10) {
    tft.fillScreen(C_NEGRO); tft.setTextSize(3); tft.setTextColor(C_NARANJA);
    tft.setCursor(60, 100); tft.print(scorePlayer >= 10 ? "VICTORIA!" : "DERROTA");
    delay(3000); pantallaHome();
  }
}

// --- SETUP Y LOOP PRINCIPAL ---

void setup() {
  tft.begin(tft.readID());
  tft.setRotation(-1); 
  for(int i=0; i<15; i++) { matrixX[i] = i*22; matrixY[i] = random(40, 240); }
  pantallaHome();
}

void loop() {
  if (pantallaActual == PONG) {
    loopPong();
    return;
  }
  
  if (pantallaActual == MATRIX) {
    for(int i=0; i<15; i++) {
      tft.setCursor(matrixX[i], matrixY[i]);
      tft.setTextColor(C_NEGRO); tft.print((char)random(33, 126));
      matrixY[i] += 15;
      if (matrixY[i] > 160) matrixY[i] = 40;
      tft.setCursor(matrixX[i], matrixY[i]);
      tft.setTextColor(C_MATRIX); tft.print((char)random(33, 126));
    }
  }

  if (pantallaActual == MONITOR) {
    tft.fillRect(115, 60, 100, 20, C_NEGRO); 
    tft.fillRect(145, 90, 100, 20, C_NEGRO); 
    tft.setTextColor(C_BLANCO); tft.setTextSize(2);
    tft.setCursor(20, 60); tft.print("UPTIME: "); tft.print(millis()/1000); tft.print("s");
    tft.setCursor(20, 90); tft.print("FREE RAM: "); tft.print(freeRam()); tft.print("b");
    tft.setCursor(20, 120); tft.print("CPU: ATmega328P");
    delay(500);
  }

  int x, y;
  obtenerTouch(x, y);

  if (x != -1) {
    if (pantallaActual != HOME && y > 170 && x > 110 && x < 310) {
       pantallaHome(); delay(300); return;
    }

    if (pantallaActual == HOME) {
      if (y > 50 && y < 115) {
        if (x < 160) pantallaInfo();
        else {
          pantallaActual = MATRIX; tft.fillScreen(C_NEGRO); encabezado("MATRIX CODE"); 
          dibujarBoton(110, 180, 150, 45, C_AMARILLO, " VOLVER"); 
        }
      }
      else if (y > 125 && y < 190) {
        if (x < 160) {
          pantallaActual = MONITOR; tft.fillScreen(C_NEGRO); encabezado("SYS MONITOR"); 
          dibujarBoton(110, 180, 150, 45, C_AMARILLO, " VOLVER"); 
        }
        else { pantallaActual = PONG; scorePlayer = 0; scoreAI = 0; resetPelota(); }
      }
    }
    delay(50);
  }
}
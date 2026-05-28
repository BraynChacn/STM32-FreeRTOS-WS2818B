#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <Adafruit_NeoPixel.h>

// Configuración de la Tira LED
#define LED_PIN     PA0      // Pin de la STM32 conectado a la entrada de datos (DIN) de la tira
#define NUM_LEDS    16       // Cambia esto al número de LEDs que tenga tu tira

// Inicializamos el objeto de la tira de LED
Adafruit_NeoPixel tira(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// Prototipo de la función de la Tarea de FreeRTOS
void TareaAnimacionLED(void *pvParameters);

void setup() {
  // Inicializamos la tira de LEDs
  tira.begin();
  tira.show(); // Apaga todos los LEDs al inicio
  tira.setBrightness(50); // Brillo moderado (0-255) para no saturar la alimentación

  // Creación de la tarea en FreeRTOS
  xTaskCreate(
    TareaAnimacionLED,          // Función que ejecuta la tarea
    "Animacion_LED",            // Nombre interno de la tarea
    128,                        // Tamaño de la pila (Stack size en words)
    NULL,                       // Parámetros que se le pueden pasar
    1,                          // Prioridad de la tarea (1 es baja/normal)
    NULL                        // Puntero para identificar la tarea (no lo necesitamos)
  );

  // El planificador de FreeRTOS (Scheduler) se inicia automáticamente en STM32duino
}

void loop() {
  // En FreeRTOS con Arduino, el loop se queda vacío o se usa para tareas secundarias.
  // ¡No uses delay() aquí!
}

// Implementación de la tarea de la animación
void TareaAnimacionLED(void *pvParameters) {
  (void) pvParameters; // Evita alertas del compilador por variable no usada

  uint16_t tono = 0;

  // Bucle infinito de la tarea (Obligatorio en FreeRTOS)
  for (;;) {
    // Animación de ciclo de colores (Arcoíris)
    for (int i = 0; i < tira.numPixels(); i++) {
      int pixelHue = tono + (i * 65536L / tira.numPixels());
      tira.setPixelColor(i, tira.gamma32(tira.ColorHSV(pixelHue)));
    }
    
    tira.show(); // Actualiza los LEDs con el nuevo color
    tono += 256; // Avanza el color para el siguiente ciclo

    // EQUIVALENTE A DELAY EN FREERTOS: 
    // Libera el procesador durante 20 milisegundos para que otras tareas corran.
    vTaskDelay(pdMS_TO_TICKS(20)); 
  }
}
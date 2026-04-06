int valorBoton = 0;        // Guarda el valor actual del botón (0 o 1)
int valorAnterior = 0;     // Guarda el valor anterior del botón
int estadoLed = 0;         // Estado del LED (0 apagado, 1 encendido)

void setup() {
  pinMode(13, OUTPUT);    // Pin 13 como salida (LED)
  pinMode(2, INPUT);      // Pin 2 como entrada (botón)
}

void loop() {

  valorBoton = digitalRead(2);  // Leemos el estado del botón

  // Detectamos cuando el botón pasa de NO presionado a presionado
  if (valorBoton == 1 && valorAnterior == 0) {
    estadoLed = !estadoLed;     // Cambiamos el estado del LED
  }

  valorAnterior = valorBoton;   // Guardamos el estado actual para la próxima vuelta

  // Encendemos o apagamos el LED según el estado
  if (estadoLed == 1) {
    digitalWrite(13, HIGH);
  } else {
    digitalWrite(13, LOW);
  }

  delay(50);  // Pequeño delay para evitar rebotes (debounce simple)
}
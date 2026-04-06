int botonActual = 0;              // Guarda el valor actual del botón: 0 si no está presionado, 1 si está presionado
int estadoLed = 0;                // Guarda el estado del LED: 0 apagado, 1 encendido
int botonAnterior = 0;            // Guarda el valor que tenía el botón en la vuelta anterior del loop
unsigned long tiempoEncendido = 0; // Guarda el instante exacto en que se encendió el LED, usando millis()

void setup() {
  pinMode(13, OUTPUT); // Configura el pin 13 como salida, porque ahí está conectado el LED
  pinMode(2, INPUT);   // Configura el pin 2 como entrada, porque ahí está conectado el botón
}

void loop() {
  // Lee el estado actual del botón en cada vuelta del programa
  // Si el botón no está presionado, normalmente vale 0
  // Si el botón está presionado, vale 1
  botonActual = digitalRead(2);

  // Esta condición detecta una pulsación nueva
  // Pregunta:
  // - ¿ahora el botón está presionado? -> botonActual == 1
  // - ¿antes no estaba presionado? -> botonAnterior == 0
  // Si ambas cosas pasan, significa que el botón acaba de ser presionado
  if (botonActual == 1 && botonAnterior == 0) {

    // Si el LED estaba apagado
    if (estadoLed == 0) {
      estadoLed = 1;              // Cambia el estado lógico del LED a encendido
      digitalWrite(13, HIGH);     // Enciende físicamente el LED
      tiempoEncendido = millis(); // Guarda el momento exacto en que se encendió el LED
    } 
    else {
      // Si el LED no estaba apagado, entonces estaba encendido
      estadoLed = 0;              // Cambia el estado lógico del LED a apagado
      digitalWrite(13, LOW);      // Apaga físicamente el LED
    }
  }

  // Esta condición controla el tiempo que lleva encendido el LED
  // Solo se revisa si el LED está encendido
  // millis() devuelve los milisegundos desde que comenzó el programa
  // Entonces:
  // millis() - tiempoEncendido
  // calcula cuánto tiempo pasó desde que el LED se prendió
  // Si pasó 1 minuto = 60000 ms, el LED se apaga automáticamente
  if (estadoLed == 1 && millis() - tiempoEncendido >= 60000) {
    estadoLed = 0;            // Cambia el estado lógico del LED a apagado
    digitalWrite(13, LOW);    // Apaga físicamente el LED
  }

  // Guarda el estado actual del botón para la próxima vuelta del loop
  // Esto permite comparar en la próxima iteración si hubo cambio de 0 a 1
  botonAnterior = botonActual;
}
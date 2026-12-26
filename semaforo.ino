// Semaforo inteligente — Arduino
// Pinos: verde=8, amarelo=9, vermelho=10, pedestre verde=11, pedestre vermelho=12, botao=2
const int VERDE = 8, AMARELO = 9, VERMELHO = 10;
const int PED_VERDE = 11, PED_VERMELHO = 12, BOTAO = 2;

enum Estado { CARRO_VERDE, CARRO_AMARELO, PEDESTRE };
Estado estado = CARRO_VERDE;
unsigned long inicioEstado = 0;
bool pedidoPedestre = false;

void aplicar() {
  digitalWrite(VERDE, estado == CARRO_VERDE);
  digitalWrite(AMARELO, estado == CARRO_AMARELO);
  digitalWrite(VERMELHO, estado == PEDESTRE);
  digitalWrite(PED_VERDE, estado == PEDESTRE);
  digitalWrite(PED_VERMELHO, estado != PEDESTRE);
}

void mudar(Estado novo) { estado = novo; inicioEstado = millis(); aplicar(); }

void setup() {
  for (int p = 8; p <= 12; p++) pinMode(p, OUTPUT);
  pinMode(BOTAO, INPUT_PULLUP);
  aplicar();
}

void loop() {
  if (digitalRead(BOTAO) == LOW) pedidoPedestre = true;  // botao pressionado
  unsigned long decorrido = millis() - inicioEstado;

  switch (estado) {
    case CARRO_VERDE:
      if (pedidoPedestre && decorrido > 5000) { pedidoPedestre = false; mudar(CARRO_AMARELO); }
      break;
    case CARRO_AMARELO:
      if (decorrido > 2000) mudar(PEDESTRE);
      break;
    case PEDESTRE:
      if (decorrido > 6000) mudar(CARRO_VERDE);
      break;
  }
}

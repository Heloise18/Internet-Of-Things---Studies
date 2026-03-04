
int flagbotao = 0;

hw_timer_t *timer = NULL;
hw_timer_t *timerDelay = NULL;
int tempo = 0;

int PinosLeds[6] = {2,4,16,17,5,18};
volatile int somar = -1;
volatile int Posicao = 0;
volatile bool on = false;

void IRAM_ATTR funcaoBoa(){
  if (flagbotao != 1){
    flagbotao = 1;
    tempo = 200;
  }
}

void ontimer(){

  if(flagbotao == 1){
    if (tempo > 0){
      tempo--;

    }else{
      flagbotao = 0;

      if(!digitalRead(pino)){
        somar *= -1;
      }
    }
  }
}

void led(){
  on = true;
}

void setup() {
  Serial.begin(9600);

  timer = timerBegin(1000000);
  timerAttachInterrupt(timer, &ontimer);
  timerAlarm(timer, 1000, true,0);

  timerDelay = timerBegin(1000000);
  timerAttachInterrupt(timerDelay, &led);
  timerAlarm(timerDelay, 500000, true,0);

  attachInterrupt(
    digitalPinToInterrupt(pino),
    funcaoBoa,
    FALLING
  );
}

void loop() {
  digitalWrite(PinosLeds[Posicao], 1);

  if(on){
    on = false;
    digitalWrite(PinosLeds[Posicao], 0);
    Posicao = Posicao + somar;
    if(Posicao > 5) Posicao = 0;
    if(Posicao < 0) Posicao = 5;
  }

}



#define Potenciometro 2
#define led2 18
#define led3 19
#define led4 21
#define led5 22
#define led6 23     


int leds[5] = {18, 19, 21, 22, 23}

int binarios[32][5] = {
  {0,0,0,0,0}, // 0
  {0,0,0,0,1}, // 1
  {0,0,0,1,0}, // 2
  {0,0,0,1,1}, // 3
  {0,0,1,0,0}, // 4
  {0,0,1,0,1}, // 5
  {0,0,1,1,0}, // 6
  {0,0,1,1,1}, // 7
  {0,1,0,0,0}, // 8
  {0,1,0,0,1}, // 9
  {0,1,0,1,0}, // 10
  {0,1,0,1,1}, // 11
  {0,1,1,0,0}, // 12
  {0,1,1,0,1}, // 13
  {0,1,1,1,0}, // 14
  {0,1,1,1,1}, // 15
  {1,0,0,0,0}, // 16
  {1,0,0,0,1}, // 17
  {1,0,0,1,0}, // 18
  {1,0,0,1,1}, // 19
  {1,0,1,0,0}, // 20
  {1,0,1,0,1}, // 21
  {1,0,1,1,0}, // 22
  {1,0,1,1,1}, // 23
  {1,1,0,0,0}, // 24
  {1,1,0,0,1}, // 25
  {1,1,0,1,0}, // 26
  {1,1,0,1,1}, // 27
  {1,1,1,0,0}, // 28
  {1,1,1,0,1}, // 29
  {1,1,1,1,0}, // 30
  {1,1,1,1,1}  // 31
};                      

int lin = 0;

void setup() {

  pinMode(18, OUTPUT);
  pinMode(19, OUTPUT);
  pinMode(21, OUTPUT);
  pinMode(22, OUTPUT);
  pinMode(23, OUTPUT);
  Serial.begin(9600);

  timer = timerBegin(1000000);
  timerAttachInterrupt(timer, &ontimer);
  timerAlarm(timer, 1000, true,0);

  attachInterrupt(
    digitalPinToInterrupt(pino),
    funcaoBoa,
    FALLING
  );
}


void loop() {   

  Serial.print(lin);
  for(int col = 0; col <= 5; col++){
    digitalWrite(leds[i],binarios[lin][col]);
    Serial.print(col);
    delay(1000);
  }
  lin++;

                                                                             
}






// PSEUDOCODIGO DA CONVERSÃO

// for(lista de BINARIOS){
// ver tamanho da lista
//  realizar a conta de potencia pegando o temanho da list e diminuindo até o ultimo, e multiplaicando a base 2 com o numero

// 1   0   1   1   0
// 2⁴  2³  2²  2¹  2⁰

  
// 	if( numero binario != 0 ){
// 		pegar resultado da potencia base 2 e 
// 		guardar na lista soma
// 	}

// }

// for(list SOMA){
// 	somar cada item da lista
// 	resultado no numero decimal
// }



  // digitalWrite(18, 1); 
  // digitalWrite(19, 1); 
  // digitalWrite(21, 1); 
  // digitalWrite(22, 1); 
  // digitalWrite(23, 1);

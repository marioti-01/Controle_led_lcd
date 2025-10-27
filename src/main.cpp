#include <Arduino.h>
#include <Bounce2.h>
#include <LiquidCrystal_I2C.h>


LiquidCrystal_I2C lcd(0x27, 20,4);


Bounce btn1 = Bounce();
Bounce btn2 = Bounce();

#define pinLed 2
#define pinBotao1 23
#define pinBotao2 19

int valorRemapeado;
bool estBotaoAnt = 1;
bool estBotao = 1;
int estLed = 0;

int contador;

void setup()
{

  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.begin (20, 4);

  pinMode(pinLed, OUTPUT);
  btn1.attach(23, INPUT_PULLUP); // substitui o pinMode
  btn2.attach(19, INPUT_PULLUP);

  

}

void loop()
{
  btn1.update(); // substitui o digitalRead
  btn2.update();

  // Serial.println(btn.fell()); //quando é pressionado
  // Serial.println(btn.read()); // le o botão e retorna a leitura
  // Serial.println(btn.rose()); //retorna true quando o botão for solto
  // Serial.println(btn.changed()); //retorna true quando existe uma alteração
  // Serial.println(btn.currentDuration()); // retorna o tempo do estado atual do botão
  // Serial.println(btn.previousDuration()); // retorna o tempo do estado anterior do botão

  /*

    if(estBotaoAnt == 1 && estBotao == 0)
    {
      estLed = !estLed;
      contador ++;
    }

    digitalWrite(pinLed, estLed);
    estBotaoAnt = estBotao;

    Serial.println(contador);
  */
  /*
  if(btn.fell())
    {
      estLed = !estLed;
      contador ++;
    }

    digitalWrite(pinLed, estLed);
   // Serial.println(btn.fell());
   Serial.println(contador);
  */

  if (btn1.fell())
  { 
    if(estLed < 100)
    {
      estLed += 10;
      lcd.setCursor(0,0); 
      lcd.print(estLed);
      lcd.setCursor(3,0); 
      lcd.print("%"); 
    }
  }
  if (btn2.fell())
  {
     if(estLed > 0)
    {
      estLed -= 10;
      lcd.setCursor(0,0); 
      lcd.print(estLed);  
      lcd.setCursor(3,0); 
      lcd.print("%");  
    }
  }
  if(estLed <= 90)
    {
      lcd.setCursor(2,0); 
      lcd.print(" ");
    }

  valorRemapeado = map(estLed, 0, 100, 0, 255);
  analogWrite(pinLed, valorRemapeado);
  Serial.println(estLed);

  

  delay(100);
}
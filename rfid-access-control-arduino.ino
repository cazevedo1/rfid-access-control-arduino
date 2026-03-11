#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

int ledG = 4;
int ledR = 3;
int buz = 5;

Servo catraca;

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define SS 10
#define RST  9

MFRC522 RFID(SS, RST); 

String IDtag = "";

String TagsCadastradas[] = {"8a46c4e", 
                            "52466ed2",
                            "f6ad9af"};

bool Acesso = false;

void setup() {
  pinMode(ledG, OUTPUT);
  pinMode(ledR, OUTPUT);
  pinMode(buz, OUTPUT);

  catraca.attach(2);
  catraca.write(60);

  lcd.init(); 
  lcd.backlight(); 
  lcd.clear(); 

  SPI.begin();
  RFID.PCD_Init();

  Serial.begin(9600);
  Serial.println("Aproxime o cartão...");

  delay(400);
}

void loop() {
  lerCartao();
}

void lerCartao(){
        IDtag = "";
        
        if ( !RFID.PICC_IsNewCardPresent() || !RFID.PICC_ReadCardSerial() ) {
            delay(50);
            return;
        }
             
        for (byte i = 0; i < RFID.uid.size; i++) {        
            IDtag.concat(String(RFID.uid.uidByte[i], HEX));
        }        
        
        for (int i = 0; i < (sizeof(TagsCadastradas)/sizeof(String)); i++) {
          if(  IDtag.equalsIgnoreCase(TagsCadastradas[i])  ){
              Acesso = true; 
          }
        }       
        if(Acesso == true) acessoLiberado();        
        else acessoNegado(); 
        delay(2000);
}

void acessoLiberado(){
    Serial.println("Tag Cadastrada: " + IDtag + " - ACESSO PERMITIDO"); 
    efeitoPermitido(); 
    Acesso = false;
}

void acessoNegado(){
  Serial.println("Tag NAO Cadastrada: " + IDtag + " - ACESSO NEGADO"); 
  efeitoNegado(); 
}

void efeitoPermitido(){
  int quant_som = 2; 
  for(int cont = 0; cont < quant_som; cont++){
  tone(buz,1500);
  digitalWrite(ledG, HIGH);   
  lcd.setCursor(0, 1);
  lcd.print("ACESSO PERMITIDO");
  delay(500);
        
  noTone(buz);
  digitalWrite(ledG, LOW);
  delay(100);
  lcd.clear();
  }  
  catraca.write(180);
  delay(3000);
  catraca.write(60);
}

void efeitoNegado(){
  int quant_som = 1; 
  for(int cont = 0 ; cont < quant_som; cont++){   
    tone(buz,300);
    digitalWrite(ledR, HIGH);   
     lcd.setCursor(0, 1);
  lcd.print("ACESSO NEGADO");
    delay(500); 
      
    noTone(buz);
    digitalWrite(ledR, LOW);
    lcd.clear();
    delay(500);
  } 
}
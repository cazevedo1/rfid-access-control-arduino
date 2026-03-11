# \# Arduino RFID Access Control Project

Projeto simples usando Arduino para um controle de acesso utilizando o componente RFID.



### \## Componentes



* RFID MFRC522
* Leds
* Servo Motor
* Tela LCD 16x2 I2C
* Buzzer



### \## Funcionamento



Ao aproximar um cartão do leitor RFID, o código verifica se é uma tag cadastrada e caso seja uma tag cadastrada ele executa:

* Led Verde Acende;
* Buzzer emite um som;
* LCD imprime que o aceso foi aceito;
* O Servo motor se levanta (catraca).



Caso o acesso seja negado, ele irá:

* Led Vermelho acesso;
* Buzzer emitirá um som mais agudo;
* LCD imprime que o acesso foi negado.

### 

### \## Aplicações



Alguns exemplos de aplicação prática seria para o uso em:

* Controle de acesso em escolas
* Catracas
* Fechaduras Eletrônicas



### \## Autor



Carlos Caetano
LinkedIn: www.linkedin.com/in/carlosazecaetano


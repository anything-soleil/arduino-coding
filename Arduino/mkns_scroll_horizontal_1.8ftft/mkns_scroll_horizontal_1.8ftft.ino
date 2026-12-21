/*
 * Rui Santos 
 * Complete Project Details https://randomnerdtutorials.com
 */

#include <TFT.h>  
#include <SPI.h>

#define cs   10
#define dc   9
#define rst  8

#define time 300

TFT TFTscreen = TFT(cs, dc, rst);

void showText(const char* msg){
  //generate a random color
  int redRandom = random(0, 255);
  int greenRandom = random (0, 255);
  int blueRandom = random (0, 255);

  TFTscreen.stroke(redRandom, greenRandom, blueRandom);
  TFTscreen.text(msg, 6, 52);
  delay(time);
  TFTscreen.background(0, 0, 0);
}

void setup() {
  TFTscreen.begin();
  TFTscreen.background(0, 0, 0);
  TFTscreen.setTextSize(3);
  randomSeed(analogRead(A0));
}

void loop() {
  showText("        m");
  showText("       mi");
  showText("      mis");
  showText("     miss");
  showText("    miss ");
  showText("   miss k");
  showText("  miss ko");
  showText(" miss ko ");
  showText("miss ko n");
  showText("iss ko na");
  showText("ss ko na s");
  showText("s ko na si");
  showText(" ko na siy");
  showText("ko na siya");
  showText("o na siya ");
  showText(" na siya T");
  showText("na siya T^");
  showText("a siya T^T");
  showText(" siya T^T ");
  showText("siya T^T  ");
  showText("iya T^T   ");
  showText("ya T^T    ");
  showText("a T^T     ");
  showText(" T^T      ");
  showText("T^T       ");
  showText("^T        ");
  showText("T         ");
  showText("          ");
}
#include "adc.h"
#include "Arduino.h"
#include "SPI.h"
#include "external.h"
byte chipSel = 7;
int ph = 0;
float rtd = 0;
float Vdd = 4.96;

float voltage1=0.0;
float voltage2=0.0;

int rawValue;
const int numSamples = 30;
int sampleIndex = 0;
int rawValues[numSamples];
mcp3202::mcp3202() {

}

void mcp3202:: adc_setup()
{
  pinMode(chipSel, OUTPUT);
  digitalWrite(chipSel, HIGH);
  SPI.setBitOrder(MSBFIRST);
  SPI.setDataMode(SPI_MODE3);
  SPI.begin();
  Serial.println ("ADC initilized");
}

unsigned int mcp3202::readChannel(byte thisCh)
{
  unsigned int dataIn = 0;
  unsigned int result = 0;
  digitalWrite(chipSel, LOW);
  uint8_t dataOut = 0b00000001;
  dataIn = SPI.transfer(dataOut);
  dataOut = (thisCh == 0) ? 0b10100000 : 0b11100000;
  dataIn = SPI.transfer(dataOut);
  result = dataIn & 0x0F;
  dataIn = SPI.transfer(0x00);
  result = result << 8;
  result = result | dataIn;
  //input = input << 1;
  digitalWrite(chipSel, HIGH);
  return result;
}

unsigned int mcp3202:: volt(byte ch)
{
  rawValue = adc.readChannel(ch);
  rawValues[sampleIndex] = rawValue;
  sampleIndex++;
  if (sampleIndex >= numSamples) {
    float sum = 0.0;
    for (int i = 0; i < numSamples; i++) {
      sum += (float)rawValues[i];
    }
    ph = sum / numSamples;
    sampleIndex = 0;
  }

    rtd = adc.readChannel(ch);
     voltage1 = (ph * Vdd) / 4096.0;
     voltage2 = (rtd * Vdd) / 4096.0;
//    Serial.print(voltage1);
//    Serial.print("\t");
//    Serial.println(voltage2);
//    delay(100);
  }

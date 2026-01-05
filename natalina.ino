#include <FastLED.h>

// ==========================================
// CONFIGURAÇÕES
// ==========================================
#define LED_PIN     8
#define NUM_LEDS    33
#define BRIGHTNESS  128
#define LED_TYPE    WS2812B
#define COLOR_ORDER GRB

// Pinos
#define BTN_PIN_NATAL   2
#define BTN_PIN_DISNEY  3
#define BTN_PIN_PRIDE   4
#define PIR_PIN         5   

CRGB leds[NUM_LEDS];

// --- Variáveis de Estado ---
uint8_t gCurrentPatternNumber = 0; 
bool isMotionDetected = false;     
bool manualOff = false;            
uint8_t gHue = 0;                  

// Protótipos
void checkButton(int pin, int patternIndex);
void natalVerdeVermelho();
void magiaDisney();
void orgulhoLgbt();

typedef void (*SimplePatternList[])();
SimplePatternList gPatterns = { natalVerdeVermelho, magiaDisney, orgulhoLgbt };

void setup() {
  delay(2000); // Segurança elétrica

  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(BRIGHTNESS);
  
  // Configuração dos Pinos
  pinMode(BTN_PIN_NATAL, INPUT_PULLUP);
  pinMode(BTN_PIN_DISNEY, INPUT_PULLUP);
  pinMode(BTN_PIN_PRIDE, INPUT_PULLUP);
  pinMode(PIR_PIN, INPUT); 
  
  FastLED.clear();
  FastLED.show();
}

void loop() {
  // 1. CHECAR BOTÕES
  checkButton(BTN_PIN_NATAL, 0);
  checkButton(BTN_PIN_DISNEY, 1);
  checkButton(BTN_PIN_PRIDE, 2);

  // 2. CHECAR SENSOR
  if (digitalRead(PIR_PIN) == HIGH) {
    isMotionDetected = true;
  } else {
    isMotionDetected = false;
  }

  // 3. GERENCIAR ESTADO (LIGADO/DESLIGADO)
  // A fita só exibe cor se: (NÃO foi desligada manualmente) E (Tem movimento)
  if (!manualOff && isMotionDetected) {
    
    // Executa o efeito atual
    gPatterns[gCurrentPatternNumber]();
    
  } else {
    
    // SE entrou aqui, é para apagar.
    // Usamos fadeToBlackBy repetidamente para criar o efeito suave.
    // O valor '10' controla a velocidade do fade (quanto maior, mais rápido apaga).
    fadeToBlackBy(leds, NUM_LEDS, 10);
    
  }

  // 4. ATUALIZAR HARDWARE
  FastLED.show();
  FastLED.delay(1000 / 60); 
  EVERY_N_MILLISECONDS(20) { gHue++; } 
}

// ==========================================
// LÓGICA DOS BOTÕES
// ==========================================
void checkButton(int pin, int patternIndex) {
  if (digitalRead(pin) == LOW) {
    
    if (gCurrentPatternNumber == patternIndex) {
      // Se apertou o botão do efeito atual: INVERTE o Manual Off
      manualOff = !manualOff;
    } else {
      // Se apertou outro botão: MUDA o efeito e DESTRAVA o Manual Off
      gCurrentPatternNumber = patternIndex;
      manualOff = false;
    }
    
    // Removi o FastLED.clear() daqui. 
    // Agora o loop principal cuida de apagar suavemente se manualOff for true.
    
    delay(200); // Pequeno delay apenas para evitar leitura duplicada (debounce)
  }
}

// ==========================================
// EFEITOS VISUAIS
// ==========================================

void natalVerdeVermelho() {
  CRGBPalette16 christmasPalette = CRGBPalette16(
    CRGB::Red,   CRGB::Red,   CRGB::Red,   CRGB::Red,
    CRGB::Green, CRGB::Green, CRGB::Green, CRGB::Green,
    CRGB::Red,   CRGB::Red,   CRGB::Red,   CRGB::Red,
    CRGB::Green, CRGB::Green, CRGB::Green, CRGB::Green
  );
  uint8_t loc = beat8(20); 
  fill_palette(leds, NUM_LEDS, loc, 16, christmasPalette, 255, NOBLEND); 
}

void magiaDisney() {
  // No efeito Disney, o fadeToBlackBy faz parte da animação, 
  // mas não interfere no fade global de desligamento.
  fadeToBlackBy(leds, NUM_LEDS, 20); 
  if(random8() < 60) {
    int pos = random16(NUM_LEDS);
    leds[pos] = CRGB::White; 
  }
}

void orgulhoLgbt() {
  fill_rainbow(leds, NUM_LEDS, gHue, 7);
}
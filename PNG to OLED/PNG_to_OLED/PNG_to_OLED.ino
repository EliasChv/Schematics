#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <JPEGDEC.h>

#define TFT_CS    5
#define TFT_DC   21
#define TFT_RST  22  // Use -1 only if reset is handled externally.
#define TFT_MOSI 23
#define TFT_SCLK 18

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);
JPEGDEC jpeg;

// The Marías, stored as a compressed 128 x 128 JPEG.
const char imageBase64[] =
"/9j/4AAQSkZJRgABAQAAAQABAAD/2wBDAAUDBAQEAwUEBAQFBQUGBwwIBwcHBw8LCwkMEQ8SEhEPERETFhwXExQaFRERGCEYGh0d"
"Hx8fExciJCIeJBweHx7/2wBDAQUFBQcGBw4ICA4eFBEUHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4e"
"Hh4eHh4eHh7/wAARCACAAIADASIAAhEBAxEB/8QAHAAAAQUBAQEAAAAAAAAAAAAAAwIEBQYHAQAI/8QANBAAAgEDAgUDAwMDAwUA"
"AAAAAQIDAAQRBSEGEjFBURMiYQcUcYGRoRUysRbB0SMzUlNi/8QAGgEAAwEBAQEAAAAAAAAAAAAAAgMEAQAFBv/EACIRAAMBAAIB"
"BQEBAQAAAAAAAAABAhEDITEEEhMiQVGhMv/aAAwDAQACEQMRAD8A+aQNq6BmlAfNeAOa+sPM04BTiFRtQ1G9Hh2rQaYdFFEUbUlB"
"0oq1ols5y0pAcjNKC0oLXAtnVGaIorygUrG1YA2cApPmlUnesOEGkHaltSGrAkIbpST0FKI2pJ6dq7AkRK0sCvY3oijIoihs5j4o"
"kYrmMdqXGdwMVoLDx9KMgP6UOMZNOEWtwTQtBtSgN6Ui/FKC1uC2ziivGicuBSSM0LQOiKSelEI260g0JqBN1pBojUhq4JAzXO9K"
"PzXsVwRHFaUg2ohj381zlxTGh2nMUpF3rqiiIN6wHQi4VC2GOOwGSfxRwzR3H21xDNbT45vSmjKNjzg0TS7iK21CCaaNZEjcMysS"
"AR+lSvGBsdYu7PVtOjuQA6Qklyw5VU465Zidhmi8AYn5GMa5o6REg7UKHY4xWpcKcPLd/T7VpLOBbmS8gWSOZSC8bxEFoCOozgsD"
"0O3cVl2oWsT7W3iMyZMDpQmHWpAxnmK01eLeiaFqhsw2oTZp2ydqA6Z6CltBpgG60ht6K6/vQ8b1mDEIxmulTj5pfLvnNdAPzjtR"
"JG6N5EKnB/ekFRmpBYzJiPlyx2X5+KBJCVYgqRjqD1FOcmqhuqjuaL6YwCM/NK9PfKgj4osSbgMNs70PtObIPiV2jtVRdvUOD+BU"
"Vphv7m5gs7Z5nctyworHZj48VoWu6HourRQjSxfmRWxJGvK532DEsVCjO2Mnrmn9j9N+KXtvW07QYrf7tAi3Et3GZAmMHAzhOYdS"
"MnH5NKrN1vCzhqVC0h0uxearfkOHCzdQ3MD2Jz3yRnPzVp4S4n1Ph/1FsHCrKylvO3XH5FRNt9P+JdCkD39onLPkK0Uyybg9wOlS"
"3+nbuKNWlkhjyOhbcfnFMyLnH2iLnqvkdSaLfcQ6edHttXu9BsdUsbglGme1VZI37o2B1+e9VvivT9FvuFG1zStG/pxWZQOWRirq"
"dj7T03IqQ4dubaHhuPhy6KSi+mbmLKW9NgQRygfjOfzU7xNJpNjwNNZs0bRJbFY1kX0zns2D871Fnx2lK/f8NX3lt/z/AE+f9dvp"
"LTkhhiLTSf8Ab2yM5p79hqEFmJL30GlU8sohcN6ZPTmx0/xSbPXrSw1iO+JmBhRgrIitknHUHtkA0wvuMrq91g3kkEaySkIQW9hH"
"TBGN1qu1jOnjbnEhzJSVXzUhqy2JuA1jlVI96b8qn/5J3x+aZhd66ZFnFiyQSNvFddAG5UPMe5xR4YGkHUKo6ljgV0FUBC756mm4"
"Dogl1b3CvTZlcyZIJ7/NOmMcg9y4+RRbfT5ZAzQFHAGSOYZx+KPDPcNLVI3cC5LBO5QDNLmijWXEKMU7M3U0WCImdUMbMSeijc1Z"
"rfStR9MJb6csERUtzXUignFY2l5M7fgirSLk0q4dJkgPKoZP/aMjP6jY1do9flP0/jvIueREjVTjYgqRtntkYOfzWY6tcajNrMnD"
"9pas12RzPHGwIGR5zgdRv2qf4ZGsWt/dcEayqwtcQpKpADL6akHO3fGd/PWk0pY+JtLS9cBR3XEdpLc34a3QuRGRuWXz87n/ADVk"
"k4Ktoomka7fYZZfTyf4NOeGL3TbZpf8ArRoI8RxoRy8qjsBUXrv1T4JttT+xbW42KtiVo42dQfGQMZ/FR3XK+TI6RTMTnY3e10Lh"
"nXlkuLlfvOTEXMOUAHbb5NN+KILXX5Lez9qrdvyuXb3YwSCCM4HnNTVpo3DnEOrWXENldR3tvHHhEHSUju2d9j2IqK4j4i0Wy4+0"
"mH7e3WMCWO4kVQMFhygEgb4/3rV9q61tIT48+D56+oWj3PD/ABLdaVK3OIiPTZdw6EAgioHSo3Opwc6si+oMllO1bT9fbSDT54dT"
"0+Q/cM3LlhzDl+Pwf8msM1G6urh2aeVmz26D9ulOqvqqKuNNpyi+W09rPzLDcxzMP7uU5xTlYce5j7ew81l8E01vKssMjxuvQqcG"
"rpwxxHbz8tvqJVJcYV22Rvz4P8UXF6ibePom5vS1C2e0TxbmHu2UdAKPaAxMJxCsmP7VcZBPnFKIgUgrmVj+1FvWuTEiSErtsMY2"
"qrCLRnuDkU4hcIyuvMuPBrkup6RC+Ak8g8rjH8060zVeEriUQ3F5Laynos6coP4O4Nc6SDXFVfg14pubZ9G9VHdJ1kXDFQAcnBz/"
"AJqo3s9zaTc39SVsthDzMCw879BUrqd7BxBrX9O0xZrewhHM0sy+5j/5EdvgfqajbjSm0++l+6uYrh3XKyDblXsMHodtxUXqPU/G"
"tRVEuJ+xJaHxRbaFdTTBop4b6Hkm5ouflYDYHyCQPirV9MtY0/VOJLrXNWt45IpYRCsJXJXzykn2jO+B8Cs5h022nkZ2kTr1UYP8"
"UxleaG6lS3eYJC45W5iDv2JHWkcXqlyV2sGSpr6z5NE+oHHWiTLfabpGnXNlCsbqkkb+55Ogyc7J1JHX8VnvBGqWmmcUWF/qESz2"
"sMvNJGycwYYOMjxnFAvVuCS08kj+oucc3TPk0306zaS6VHhkkUjOEG/Wj5Kp0kvBTEypZvNx9SLCS6tr/Q05ri3YG7UAqJ4yMEj2"
"gFlwPG3nFWy20/gm6vRxBqazXQ1J0MKBiY42I32Hk/tWH6Td2mlTJcwaLc+0e5HlPIw7g+3OPjNTGucW61diOztdNjsobeQPGLaL"
"lGQNvjFN9njHn97JaW/hsPFlxw5EyWM2kw3cfIWi9SEMFwMlTnPbvVD1+z4AuLBL6Hh+3R5QfZHIUxjr0O1UK+1DiHUH9S4lumYd"
"MyYx+1Qs8OppcxepJJ6Zf+3mOD8GjlRK86dlP9wa8V2WnRSmfS4ZI4DIVwz822Mjp0o3DOiW+rKtw1wqmJwJ4OXHMOxB7Z/5o+ow"
"3N1ZSRkEL1wOmR02oHBvrWWswyzwTrayn05WEZIAPf8AQ0Hsn5NzpjPdT4nj7Rq9jccPemBc20lu0YwoiPXwB22+ajLm8eeYsRzD"
"OxYDOKeT21kIVkgzKpGQ3mmTFQdlquVh5V1vTRl1xflAcEvI3Ut2ppLdGZMOuc9u35q4XnAFz/TDNb3BlvFGTFgBW+AfP5qmTwXF"
"rcNFPA0Ui9UkUhh+hqLldp9+D2+NxX/I90zVriCQRGZgeivzdvBp9c6paFBywGW4JwOckj85NQD4bG2/bFFt09edUYsGY8u1BNb9"
"Wkza45fZfeH1W3sUViJHb3M3Ljr2HxTi24T1DV3l1DSrJLiBnCzRow5kkG+cHsR4qMt7kQEKm6qMVov0SuS91q9vnK4jkA/VhVXJ"
"KUdfhHO6RbcDQDSOe7t7ufUWPVFHop8ZO7H8bU74V4EuZr0xwRNCr+4mQEIorXogp6gHHkU/hkCjY1FdDFpSj9MVa1dDqSF2UgD0"
"jg5HfeuWP00ZyG1G8jjHLusALEH8kDNX1bnHium6Hmke6vARUF+m2iJ/fcXcnxlV/wBq9dfT3hh4PTaykYgghzO3MCKtT3I80B58"
"96KatGNIrl3w1pv2z2yWNukLDBREAB/aoo6EkNrLaXE5lgJBiaWMMU+Djr+auUkimmF1ysKonkr9FuEUybTovt+TA5cbbY2qCvdK"
"ZSTGdvFXe/Vd9qgbzAJqmLYi+JMg59Qgt4ueSUIo81RuMdWbV4/toLWAoDtJKuX/AE8UGNb3UZcklvk9BU9p3D9umGuGMp8DYV1O"
"q6nwHL9r1lI03h3UrxyIIFPYncgU6veHr7RLuKW+aH3oSgRskH5/etRs4lhjVI0CKOgAxWe8fXv3mv8A2/qMFt0xhT3O/wDxQzxK"
"eyhclU8I5pcLn9K0P6GSGPW9SOfabZf356y4swKxk55d8n+K0r6NZjXUbk7cxjjB/AJP+RTLeyznOGzx3I80YXO2xqupd7daPFdn"
"HWpHJxNG4PZq4Z281GpPnvRVfI61mHD31j5pDz4602ZttzTaWYjIJrsOHclzjvTaS6OdzTKWU5603eU770SRjDXMxOcVD3gDGnkj"
"kjGaY3A23FNl4A0f/9k=";

uint8_t jpegData[(sizeof(imageBase64) * 3) / 4 + 4];

int base64Value(char c) {
  if (c >= 'A' && c <= 'Z') return c - 'A';
  if (c >= 'a' && c <= 'z') return c - 'a' + 26;
  if (c >= '0' && c <= '9') return c - '0' + 52;
  if (c == '+') return 62;
  if (c == '/') return 63;
  return -1;
}

size_t decodeBase64() {
  uint32_t accumulator = 0;
  int bitCount = 0;
  size_t outputLength = 0;

  for (size_t i = 0; imageBase64[i] != '\0'; i++) {
    char c = imageBase64[i];
    if (c == '=') break;

    int value = base64Value(c);
    if (value < 0) continue;

    accumulator = (accumulator << 6) | (uint32_t)value;
    bitCount += 6;

    if (bitCount >= 8) {
      bitCount -= 8;
      jpegData[outputLength++] =
          (uint8_t)((accumulator >> bitCount) & 0xFF);
    }
  }

  return outputLength;
}

int drawImageBlock(JPEGDRAW *block) {
  tft.drawRGBBitmap(
    block->x,
    block->y,
    block->pPixels,
    block->iWidth,
    block->iHeight
  );
  return 1;
}

void showError(const char *message) {
  Serial.println(message);
  tft.fillScreen(ST77XX_BLACK);
  tft.setCursor(4, 8);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setTextWrap(true);
  tft.println(message);
}

void setup() {
  Serial.begin(115200);

  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  tft.initR(INITR_144GREENTAB);
  tft.setRotation(2);  // Rotate the display 180 degrees.
  tft.fillScreen(ST77XX_BLACK);

  size_t imageSize = decodeBase64();

  if (imageSize != 3314) {
    showError("Image data incomplete. Copy the full sketch.");
    return;
  }

  if (!jpeg.openRAM(jpegData, (int)imageSize, drawImageBlock)) {
    showError("Could not open image.");
    return;
  }

  jpeg.setPixelType(RGB565_LITTLE_ENDIAN);
  int success = jpeg.decode(0, 0, 0);
  jpeg.close();

  if (!success) {
    showError("Image decoding failed.");
  } else {
    Serial.println("New image displayed.");
  }
}

void loop() {
  // The picture stays on screen.
}

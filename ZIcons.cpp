/*!
 * @file ZIcons.cpp
 *
 * @mainpage ZIcons reuse Adafruit_NeoMatrix
 *
 * @section intro_sec Introduction
 *
 * Arduino library to control single and tiled matrices of WS2811- and
 * WS2812-based RGB LED devices such as the Adafruit NeoPixel Shield or
 * displays assembled from NeoPixel strips, making them compatible with
 * the Adafruit_GFX graphics library.
 * It displays images.
 * ou should includes some image from ./extras/16x16/....cpp
 */


#include <Adafruit_NeoMatrix.h>
#include <Adafruit_NeoPixel.h>
#include <ZIcons.h>

// Constructor for single matrix:
ZIcons::ZIcons(int w, int h, uint8_t pin,
		uint8_t matrixType, neoPixelType ledType)
: Adafruit_NeoMatrix( w,  h,  pin,
                                        matrixType,  ledType) {}

// Constructor for tiled matrices:
ZIcons::ZIcons(uint8_t mW, uint8_t mH, uint8_t tX,
		uint8_t tY, uint8_t pin,
		uint8_t matrixType, neoPixelType ledType)
: Adafruit_NeoMatrix( mW,  mH,  tX,
		 tY,  pin,
		 matrixType,  ledType) {
}

#define RGB332_2_RGB888(c) ((c & 0xe0)<<(16)) +  (( c &0x1c)<<(8+4) )     + ((c & 0x3)<<(5) );
//#define RGB888_2_RGB565(c)   ( (((c+0x40000)&0xf80000)>>(3+16-5-6))+(((c+0x200)&0xfc00)>>(2+8-5))+(((c+4)&0xf8)>>(3)) )
#define RGB888_2_RGB565(c)   ( (((c)&0xf80000)>>(3+16-5-6))+(((c)&0xfc00)>>(2+8-5))+(((c)&0xf8)>>(3)) )


/** display an image or an icon from table img to coordinate x0,y0
the image size is Xsize,Ysize
the color palette is RGB565 stored in a uint16_t type.
 */
void ZIcons::display(int x0,int y0,int xsize,int ysize,uint16_t* img )
{
	//this->fillScreen(0);

	//matrix.show();
	for(int y=0;y<ysize;y++)
		for(int x=0;x<xsize;x++)
			//  matrix.setPixelColor( i, color);
		{  int i=x+y*xsize;
		uint32_t c=img[i];

			if(TransparentColor!=c)
			this->drawPixel( x0+x,(y0+y), c /*matrix.Color((uint8_t)((icone[i]>>16)&0xff),(uint8_t)((icone[i]>>8)&0xff),(uint8_t)(icone[i]&0xff))*/);

		}
//	this->show();
}
/** display an image or an icon from table img to coordinate x0,y0
the image size is Xsize,Ysize
the color palette is RGB332 stored in a uint8_t type.
 */
void ZIcons::display(int x0,int y0,int xsize,int ysize,uint8_t * img )
{
	//fillScreen(0);

	//matrix.show();
	for(int y=0;y<ysize;y++)
		for(int x=0;x<xsize;x++)
			//  matrix.setPixelColor( i, color);
		{  int i=x+y*xsize;
		uint32_t c=img[i];
		c=RGB332_2_RGB888(c);
		c=RGB888_2_RGB565(c);

			if(TransparentColor!=c)
			drawPixel( x0+x,(y0+y), c /*matrix.Color((uint8_t)((icone[i]>>16)&0xff),(uint8_t)((icone[i]>>8)&0xff),(uint8_t)(icone[i]&0xff))*/);

		}
	//show();
}
/** display an image or an icon from table img to coordinate x0,y0
the image size is Xsize,Ysize
the color palette is true color stored in a uint32_t type.
 */
void ZIcons::display(int x0,int y0,int xsize,int ysize,uint32_t * img )
{
	//fillScreen(0);

	//matrix.show();
	for(int y=0;y<ysize;y++)
		for(int x=0;x<xsize;x++)
		{
			uint32_t c= img[x+y*xsize];
			//    c=RGB888_2_RGB565(c);
			//  matrix.setPixelColor( i, color);
			if(TransparentColor!=c)
			{
			setPassThruColor( c);
			this->drawPixel( x0+x,(y0+y), c /*matrix.Color((uint8_t)((icone[i]>>16)&0xff),(uint8_t)((icone[i]>>8)&0xff),(uint8_t)(icone[i]&0xff))*/);
			}
		}
	setPassThruColor();
	//show();
}

  void ZIcons::setTransparentColor(uint32_t c)
  {TransparentColor=c;}
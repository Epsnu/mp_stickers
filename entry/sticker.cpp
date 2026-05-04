#include "Image.h"
#include "StickerSheet.h"
#include <iostream>

int main() {

  Image alma; alma.readFromFile("../data/alma.png");
  StickerSheet sheet(alma);
  

  Image i; i.readFromFile("../data/i.png");
  Image p; p.readFromFile("../data/penguin.png");


  sheet.addSticker(i,0,0);
  sheet.addSticker(p,300,400);
  StickerSheet sheet2(sheet);
  StickerSheet sheet3 = sheet;
  sheet2.removeSticker(0);
  sheet2.removeSticker(0);
  // sheet3.removeSticker(0);
  

  Image output = sheet3.render();
  output.scale(10000, 200);
  

  output.writeToFile("sheet.png");
  std::cout << "Reached end of 'main'" << std::endl;

  return 0;
}
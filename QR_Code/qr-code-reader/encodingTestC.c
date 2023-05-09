# include <stdio.h>
# include "shoco.h"
# include <string.h>


char BUFFER[256];

//encode/compress function
void encodeData(int storageCabinet, int floor, const char* type, const char* description){
  char typeBuffer[64];
  char descriptionBuffer[64];
  shoco_compress(type, strlen(type), typeBuffer, 64);
  shoco_compress(description, strlen(description), descriptionBuffer, 64);
  sprintf(BUFFER, "%d %d %s %s", storageCabinet, floor, typeBuffer, descriptionBuffer);

}

void decodeData(int storageCabinet, int floor, char* type, char* description){
    char typeBuffer[16];
    char descriptionBuffer[64];
    sscanf(BUFFER, "%d %d %s %s", &storageCabinet, &floor, typeBuffer, descriptionBuffer);
    shoco_decompress(typeBuffer, 64, type, 64);
    shoco_decompress(descriptionBuffer, 64, description, 64);
}


  int main(){
    int storageCabinet = 1;
    int floor = 2;
    const char type[] = "Sand";
    const char description[] = "Fine-grained material";
    encodeData(storageCabinet, floor, type, description);
    printf("%s\n", BUFFER);
    int storageCabinet2;
    int floor2;
    char type2[64];
    char description2[64];
    decodeData(storageCabinet2, floor2, type2, description2);
    printf("%d\n", storageCabinet2);
    printf("%d\n", floor2);
    printf("%s\n", type2);
    printf("%s\n", description2);
   return 0;
}
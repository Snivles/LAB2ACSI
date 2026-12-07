#include <iostream>
#include <stdio.h>
#include <string>
#include <cstring>
#include <fstream>
using namespace std;


void maketable(int chastot[], int a[], int b[], const string &text){
    int len = text.length();
    for (int i = 0; i<256;i++){
        chastot[i] = 0;
        a[i] = 0;
        b[i] = 0;
    }
    for (int i =0; i < len;i++){
        unsigned char element = text[i];
        chastot[element]++;
    }
    int pos = 0;
    for (int i = 0; i < 256; i++){
        if (chastot[i] > 0){
            a[i] = pos;
            b[i] = pos + chastot[i];
            pos = b[i];
        }
    }
}


void writebit(unsigned char res[], int &bitposition, int bit){
    int bytepos = bitposition / 8;
    int bitinbyte = 7 - (bitposition % 8);
    if (bit==1){
        result[bytepos] |= (1 << bitinbyte);
    }
    else{
        result[bytepos] &= ~(1 << bitinbyte);
    }
    bitposition++;
}

bool encode(string &inputpath, string &outputpath){
    FILE* inputfile = fopen(inputpath.c_str(), "r");
    if (inputfile == NULL) {
        cout << "error with open file " << inputpath << endl;
        return false;
    }
    fseek(inputfile, 0, SEEK_END);
    int filesize = ftell(inputfile);
    fseek(inputfile, 0, SEEK_SET);
    char* buffer = new char[filesize + 1];
    int bytesread = fread(buffer, 1, filesize, inputfile);
    buffer[bytesread] = '\0';
    fclose(inputfile);

    string text(buffer, bytesread);
    delete[] buffer;

    int len = text.length();
    if (len == 0) {
        cout << "File is empty" << endl;
        return false;
    }

    int chastot[256];
    int a[256];
    int b[256];
    maketable(chastot,a,b,len);
    int overall = len;


    unsigned long long l = 0;
    unsigned long long h = 4294967295;

    int countbits = len * 8 + 100;
    int countbytes = (countbits-7)/8;
    unsigned char *encoded = new unsigned char[countbytes];
    for (int i = 0; i < countbytes;i++){
        encoded[i] = 0;
    }

    int totalbits=0
    int bitstofollow =0;

    for (int i = 0; i < len; i++){
        unsigned char symbol  = text[i];
        unsigned long long range = h - l+1;
        unsigned long long newl = l + (unsigned long long)a[symbol] * range / overall;
        unsigned long long newh = l + (unsigned long long)b[symbol] * range / overall-1;
        l = newl;
        h = newh;
        while(true){
            if (h < 2147483648){
                writebit(encoded,totalbits,0);
                for(int j =0;j < bitstofollow;j++){
                    writebit(encoded,totalbits,1);
                }
                bitstofollow=0;
                l = l<<1;
                h = (h<<1)|1;
            }
            else if (l >=2147483648){
                writebit(encoded, totalbits, 1);
                for (int j = 0; j < bitstofollow; j++) {
                    writebit(encoded, totalbits, 0);
                }
                bitstofollow = 0;
                l = (l - 2147483648) << 1;
                h = ((h - 2147483648) << 1) | 1;
            }
            else if (l >= 1073741824 && h < 3221225472){
                bitstofollow++;
                l = (l - 1073741824) << 1;
                h = ((h - 1073741824) << 1) | 1;
            }
            else{
                break;
            }
        }

    }
    bitstofollow++;
    if (low < 1073741824) {
        writebit(encoded, totalbits, 0);
        for (int j = 0; j < bitstofollow; j++) {
            writebit(encoded, totalbits, 1);
        }
    } else {
        writebit(encoded, totalbits, 1);
        for (int j = 0; j < bitstofollow; j++) {
            writebit(encoded, totalbits, 0);
        }
    }

    int compressedbytes = (totalbits + 7) / 8;

    FILE* outputfile = fopen(outputpath.c_str(), "w");
    if (outputfile == NULL) {
        cout << "error with create file " << outputpath << endl;
        delete[] encoded;
        return false;
    }

    fwrite(chastot, sizeof(int), 256, outputfile);
    fwrite(&len, sizeof(int), 1, outputfile);
    fwrite(encoded, 1, compressedbytes, outputfile);

    fclose(outputfile);
    delete[] encoded;

    return true;
}
bool decode(string &inputpath, string &outputpath){
    FILE* inputfile = fopen(inputpath.c_str(), "r");
    if (inputfile == NULL) {
        cout << "error with open file " << inputpath << endl;
        return false;
    }
    int chastot[256];
    int len;
    fread(chastot, sizeof(int), 256, inputfile);
    fread(&len, sizeof(int), 1, inputfile);




    return 1;
}




string decode(unsigned long long value, int chastot[], int a[], int b[], int overall, int length) {
    unsigned long long l = 0;
    unsigned long long h = 1000000000;
    string result = "";
    for (int i = 0; i < length; i++) {
        unsigned long long range = h - l;
        unsigned char found = 0;
        for (int c = 0; c < 256; c++) {
            if (chastot[c] == 0) {
                continue;}
            unsigned long long newl = l + (unsigned long long)a[c] * range / overall;
            unsigned long long newh = l + (unsigned long long)b[c] * range / overall;
            if (newl <= value && value < newh) {
                found = c;
                l = newl;
                h = newh;
                break;
            }
        }
        result += found;
    }
    return result;
}


}
int main(){

}

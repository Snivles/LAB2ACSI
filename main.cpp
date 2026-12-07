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


void write_bit(unsigned char res[], int &bitposition, int bit){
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



    for (int i = 0; i < len; i++){
        unsigned char symbol  = text[i];
        unsigned long long range = h - l+1;
        unsigned long long newl = l + (unsigned long long)a[symbol] * range / overall;
        unsigned long long newh = l + (unsigned long long)b[symbol] * range / overall-1;
        l = newl;
        h = newh;


    }
    return l;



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

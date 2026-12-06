#include <iostream>
#include <stdio.h>
#include <string>
#include <cstring>

using namespace std;


void maketable(int chastot[], int a[], int b[], const string &text , int len){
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



int main(){

}

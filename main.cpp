#include <iostream>
#include <stdio.h>
#include <string>
#include <cstring>
#include <fstream>
#include <time.h>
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
        res[bytepos] |= (1 << bitinbyte);
    }
    else{
        res[bytepos] &= ~(1 << bitinbyte);
    }
    bitposition++;
}

bool encode(const string &inputpath, const string &outputpath){
    FILE* inputfile = fopen(inputpath.c_str(), "rb");
    if (inputfile == NULL) {
        cout << "Error with open file " << inputpath << endl;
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
    maketable(chastot,a,b,text);
    int overall = len;


    unsigned long long l = 0;
    unsigned long long h = 4294967295;

    int countbits = len * 8 + 100;
    int countbytes = (countbits+7)/8;
    unsigned char *encoded = new unsigned char[countbytes];
    for (int i = 0; i < countbytes;i++){
        encoded[i] = 0;
    }

    int totalbits=0;
    int bitstofollow =0;

    clock_t start = clock();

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
    if (l < 1073741824) {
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
    clock_t end = clock();

    int compressedbytes = (totalbits + 7) / 8;

    FILE* outputfile = fopen(outputpath.c_str(), "wb");
    if (outputfile == NULL) {
        cout << "Error with create file " << outputpath << endl;
        delete[] encoded;
        return false;
    }

    int count = 0;
    for (int i = 0; i < 256; i++) {
        if (chastot[i] > 0){
            count++;
        }
    }
    fwrite(&count, sizeof(int), 1, outputfile);

    for (int i = 0; i < 256; i++) {
        if (chastot[i] > 0) {
            unsigned char symbol = i;
            fwrite(&symbol, 1, 1, outputfile);
            fwrite(&chastot[i], sizeof(int), 1, outputfile);
        }
    }


    fwrite(&len, sizeof(int), 1, outputfile);
    fwrite(encoded, 1, compressedbytes, outputfile);

    fclose(outputfile);
    delete[] encoded;

    int newheadersize = sizeof(int) + count * (1 + sizeof(int)) + sizeof(int);
    int totalcompressed = newheadersize + compressedbytes;
    double timesec = double(end-start)/CLOCKS_PER_SEC;



    cout << "Size before encode: "<< len << " byte" <<  endl;
    cout << "Encoded file: "<< totalcompressed <<  " byte" << endl;
    cout << "Percent of encoded: " << ((double)totalcompressed/ len*100)<< " %" << endl;
    cout << "Spend time: " << timesec << " sec" << endl;
    return true;
}


int readbit(unsigned char text[], int bitposition, int overallbits) {
    if (bitposition >= overallbits){
        return 0;
    }
    int byteposition = bitposition / 8;
    int bitinbyte = 7 - (bitposition % 8);
    return (text[byteposition] >> bitinbyte) & 1;
}




bool decode(const string &inputpath, const string &outputpath){
    FILE* inputfile = fopen(inputpath.c_str(), "rb");
    if (inputfile == NULL) {
        cout << "Error with open file " << inputpath << endl;
        return false;
    }
    int chastot[256];
    for (int i = 0; i < 256; i++){
        chastot[i] = 0;
    }

    int count;
    fread(&count, sizeof(int), 1, inputfile);
    for (int i = 0; i < count; i++) {
        unsigned char symbol;
        int chast;
        fread(&symbol, 1, 1, inputfile);
        fread(&chast, sizeof(int), 1, inputfile);
        chastot[symbol] = chast;
    }
    

    int len;
    fread(&len, sizeof(int), 1, inputfile);

    fseek(inputfile, 0, SEEK_END);
    int filesize = ftell(inputfile);
    int headersize = sizeof(int) + count * (1 + sizeof(int)) + sizeof(int);
    int datasize = filesize - headersize;
    fseek(inputfile, headersize, SEEK_SET);

    unsigned char *inputdata = new unsigned char[datasize];
    fread(inputdata, 1, datasize, inputfile);
    fclose(inputfile);

    int totalbits = datasize * 8;
    int a[256];
    int b[256];
    int pos = 0;
    for (int i = 0; i < 256; i++) {
        if (chastot[i] > 0) {
            a[i] = pos;
            b[i] = pos + chastot[i];
            pos = b[i];
        } else {
            a[i] = 0;
            b[i] = 0;
        }
    }
    int overall = len;
    unsigned long long l = 0;
    unsigned long long h = 4294967295;
    unsigned long long value = 0;

    for (int i = 0; i < 32; i++) {
        value = (value << 1) | readbit(inputdata, i, totalbits);
    }

    int bindex = 32;
    string result = "";

    clock_t start = clock();
    for (int i = 0; i < len; i++){
        unsigned long long range = h - l + 1;
        unsigned long long symbolpos = ((value - l + 1) * overall-1) / range;

        unsigned char symbol = 0;
        for (int j = 0; j < 256; j++) {
            if (chastot[j] > 0 && symbolpos >= a[j] && symbolpos < b[j]) {
                symbol = j;
                break;
            }
        }

        result += symbol;        

        unsigned long long newl = l + (unsigned long long)a[symbol] * range / overall;
        unsigned long long newh = l + (unsigned long long)b[symbol] * range / overall - 1;

        l = newl;
        h = newh;
        while (true) {
            if (h < 2147483648) {
                l = l << 1;
                h = (h << 1) | 1;
                value = (value << 1) | readbit(inputdata, bindex, totalbits);
                bindex++;
            }
            else if (l >= 2147483648) {
                l = (l - 2147483648) << 1;
                h = ((h - 2147483648) << 1) | 1;
                value = ((value- 2147483648) << 1) | readbit(inputdata, bindex, totalbits);
                bindex++;
            }
            else if (l >= 1073741824 && h < 3221225472) {
                l = (l - 1073741824) << 1;
                h = ((h - 1073741824) << 1) | 1;
                value = ((value- 1073741824) << 1) | readbit(inputdata, bindex, totalbits);
                bindex++;
            }
            else {
                break;
            }
        }
    }
    clock_t end = clock();
    FILE* outputfile = fopen(outputpath.c_str(), "wb");
    if (outputfile == NULL) {
        cout << "Error with create file " << outputpath << endl;
        delete[] inputdata;
        return false;
    }
    fwrite(result.c_str(), 1, result.length(), outputfile);
    fclose(outputfile);
    delete[] inputdata;

    double timesec = double(end-start) / CLOCKS_PER_SEC;
    cout << "Decoded: " << result.length()  << " byte" << endl;
    cout << "Spend time: " << timesec <<  " sec" << endl;



    return true;
}


int main(){
    int mode=0;
    while (mode != 1 && mode != 2){
        cout << "Select work mode(1 - encode , 2 - decode)"<< endl;
        cout << "Mode: ";
        cin >> mode;
        cin.ignore(10000, '\n');
        if(mode != 1 && mode !=2){
            cout << "Wrong mode , try again" << endl;
        }
    }
    char inputname[300];
    char outputname[300];
    cout << "Enter file name: ";
    cin.getline(inputname, 300);

    if (mode == 1) {
        strcpy(outputname, inputname);
        strcat(outputname, ".bin");
        encode(inputname, outputname);
    }
    else {
        strcpy(outputname, inputname);
        strcat(outputname, "_restored.txt");
        decode(inputname, outputname);
    }

    return 0;
}

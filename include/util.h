#include "util.h"
#include<iostream>
#include <cstdlib>
using namespace std;


// Primitive helper utilities, clamping, and screen control


int clampInt(int val, int minVal, int maxVal){
  if(val < minVal)
   {
    return minVal;   
   }
   if(val > maxVal)
   {
   return maxVal;
   }
   return val;
   
 }
 
 
 void trimWhitespace(char*str){
    if (str == 0) {
        return;
    }

    while (str[0] == ' ' || str[0] == '\t' ||
           str[0] == '\n' || str[0] == '\r') {

        int i = 0;
        while (str[i] != '\0') {
            str[i] = str[i + 1];
            i++;
        }
    }

    int length = 0;
    while (str[length] != '\0') {
        length++;
    }

    while (length > 0 &&
           (str[length - 1] == ' ' || str[length - 1] == '\t' ||
            str[length - 1] == '\n' || str[length - 1] == '\r')) {
        length--;
        str[length] = '\0';
    }
}
 

 
 bool stringEquals(const char*a,const char*b){
 
 int i=0;
 
 while(a[i]!='\0' && b[i]!='\0'){
 if(a[i]!=b[i])
 return false;
 i++;
 }
 return a[i]==b[i];
 
 
 }
 
 void printHeader(const char* title){
 
    cout << "====================" << endl;
    cout << title << endl;
    cout << "====================" << endl;
}
 
 
 void clearScreen(){
 std::system("clear");
 }
 
 
 
 
 

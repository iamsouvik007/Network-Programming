#include<stdio.h> 
#include<string.h>

void charToBin(char ch, char *binary){
    for(int i=7;i>=0;i--){
        binary[7-i] = ((ch>>i)&1) + '0';
    }
    binary[8] = '\0';
}

void findcrc(char *crc, char *gx, char* remainder, int binaryDataLength, int gxLength){
    for(int i=0;i<binaryDataLength;i++){
        if(crc[i]=='1'){
            for(int j=0;j<gxLength;j++){
                crc[i+j] = (crc[i+j]==gx[j]) ? '0':'1';
            }
        }
    }
    for(int i=0;i<gxLength-1;i++){
        remainder[i] = crc[binaryDataLength+i];
    }
    remainder[gxLength-1] = '\0';
}


int main(){
    char msg[100]; 
    int msgLength; 
    char binaryData[100] = "";
    int binaryDataLength; 
    char temp[1000];
    char crc[1000];
    char gx[100];
    int gxLength; 
    char remainder[100];
    int remainderLength; 

    printf("Enter the message: ");
    scanf("%s", msg);
    msgLength = strlen(msg);
    printf("Your message is: %s\n", msg );

    // Convert message to binary'
    for(int i=0;i<msgLength;i++){
        char binary[9];
        charToBin(msg[i], binary);
        strcat(binaryData, binary);
    }
    printf("Binary data: %s\n", binaryData);
    binaryDataLength = strlen(binaryData);
    strcpy(temp, binaryData);

    printf("Enter the generator polynomial: ");
    scanf("%s", gx);
    gxLength = strlen(gx);

    for(int i=0; i<gxLength-1;i++){
        temp[binaryDataLength+i] = '0';
    }
    temp[binaryDataLength+gxLength-1] = '\0';

    strcpy(crc, temp); 

    findcrc(crc, gx, remainder, binaryDataLength, gxLength);
    printf("Remainder: %s\n", remainder);

    strcat(binaryData, remainder);
    printf("Final data with CRC: %s\n", binaryData);



// Receiver side 

    findcrc(binaryData, gx, remainder, binaryDataLength, gxLength);
    printf("Remainder at receiver side: %s\n", remainder);

    int checkError = 0;
    for(int i=0;i<gxLength-1;i++){
        if(remainder[i]=='1'){
            checkError = 1;
            break;
        }
    }

    if(checkError == 0){
        printf("No error found in the received data.\n");
    } else {
        printf("Error found in the received data.\n");
    }

    return 0;



}






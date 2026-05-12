#include <stdio.h>
#include <string.h>

#define MAX_SIZE 10000

struct Order {
    unsigned long unixTime;
    float askPrice;
    float askQuantity;
    int orderCount;
    float bidPrice;
    float bidQuantity;

};

int main(void){
    FILE *filePtr = fopen("SOLaskBid.txt", "r+");
    char arr[MAX_SIZE];
    if(filePtr == NULL){
        printf("FILE NOT READ");
        return 1;
    }
    //i iterator for testing. 
    int i = 0;
    //////
   
    while(fgets(arr, MAX_SIZE, filePtr) && i < 3){
        struct Order order;
        int length = strlen(arr);
        //Returns pointer to first character. 
        char *askStr = strstr(arr, "\"asks\":[[");
        char *bidStr = strstr(arr, "\"bids\":[[");
        if(askStr != NULL){
            printf("Hello world we are not null");
            //terate infront of askStr by 9. 
            askStr += 8;
        }
        while(
            askStr != NULL && askStr < bidStr
        ){
            if(sscanf(askStr, " [\"%f\",\"%f\",\"%d\"]", &order.askPrice, &order.askQuantity, &order.orderCount) == 3 ){
                printf("The ask price is %f\n", order.askPrice);
                printf("The ask quantity is %f\n", order.askQuantity);
            } else {
                break;
            }
            //Give to C plus plus function to store????

           
            //Set to the end
            askStr = strchr(askStr, ']');
            //Give pointer of the next [
            if (askStr != NULL) {
                askStr = strchr(askStr + 1, '[');
            }
        }

        
        //Do the same for bids ->make separate head function


        /////////////
        i++;
    }
    // fclose(filePtr);
    return 0;

}
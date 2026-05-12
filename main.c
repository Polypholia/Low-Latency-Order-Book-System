#include <stdio.h>
#include <string.h>

#define MAX_SIZE 10000
#define UNITS 5

struct Order *askLoop(char *askStr, char *bidStr);
struct Order *bidLoop(char *bidStr);
struct Order *findTime(char *timeStr);

struct Order {
    unsigned long long unixTime;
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
    //Depending on the number of entires of time 
    while(fgets(arr, MAX_SIZE, filePtr) && i < 3){
        struct Order order;
        int length = strlen(arr);
        /////////////////////FINDS BIDS/ASKS NUMBERS///////////////////////////////////
        //Returns pointer to first character. 
        char *askStr = strstr(arr, "\"asks\":[[");
        char *bidStr = strstr(arr, "\"bids\":[[");
        if(askStr != NULL){
            printf("Hello world we are not null");
            //terate infront of askStr by 8 so we start at [
            askStr += 8;
        }
        askLoop(askStr, bidStr);

        if(bidStr != NULL){
            printf("Hello world we are not null");
            //terate infront of askStr by 9. 
            bidStr += 8;
        }
        bidLoop(bidStr);
        /////////////
        i++;
        ////////////

        /////////////////////FINDS TIME///////////////////////////////////
         //
        char *timeStr = strstr(arr,"\"ts\":");
        ////// findTime not called yet
        order.unixTime = 67;
         printf("The time before %lu", order.unixTime);
        if(timeStr != NULL){
            timeStr += 5;
            printf("%c IS THE CHAR", *timeStr);
        }
        //We must include " as the printf("%c IS THE CHAR", *timeStr) is where timeStr starts. 
        if(sscanf(timeStr, " \"%lu\"", &order.unixTime) == 1){
            printf("The time is %lu\n", order.unixTime);
        }
        //First 10 digits are seconds and larger. 
        //11th digit 0.1 /s
        //12th digit 0.01/s
        //12th digit 0.001/s -> 1 millisecond

        unsigned long long time = order.unixTime;

        time = time % (24 * 60 * 60);
        //Leaves the remainder of the seconds this year
        unsigned long long milliseconds = time % 1000;
        time /= 1000;
        unsigned long long seconds = time % 60;
        time /= 60;
        unsigned long long minutes = time % 60;
        time /= 60;
        unsigned long long hours = time % 24;
        time /= 24;
        unsigned long long days = time;

    }
    
    fclose(filePtr);
    return 0;

}

struct Order *askLoop(char *askStr, char *bidStr){
    struct Order order;
    while(
            askStr != NULL && askStr < bidStr
        ){
            //askStr MUST START from [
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
    return NULL;
}


struct Order *bidLoop(char *bidStr){
    struct Order order;
    while(
            bidStr != NULL
        ){
            if(sscanf(bidStr, " [\"%f\",\"%f\",\"%d\"]", &order.askPrice, &order.askQuantity, &order.orderCount) == 3 ){
                printf("The bid price is %f\n", order.askPrice);
                printf("The bid quantity is %f\n", order.askQuantity);
            } else {
                break;
            }
            //Give to C plus plus function to store????
            //Set to the end 
            bidStr = strchr(bidStr, ']');
            //Give pointer of the next [
            if (bidStr != NULL) {
                bidStr = strchr(bidStr + 1, '['); // (will be NUll if anotehr is not found)
            }
        }
    return NULL;
}

struct Order *findTime(char *timeStr){
        struct Order order;
         if(timeStr != NULL){
            timeStr += 5;
        }
        unsigned long long timeArr[UNITS];
        ///Change  unixTime to an array. 
        if(sscanf(timeStr, " \"%lu\"", &order.unixTime) == 1){
            // printf("The time is %lu\n", order.unixTime);
            unsigned long long time = order.unixTime;
            time = time % (24 * 60 * 60);
            unsigned long long milliseconds = time % 1000;
            time /= 1000;
            unsigned long long seconds = time % 60;
            time /= 60;
            unsigned long long minutes = time % 60;
            time /= 60;
            unsigned long long hours = time % 24;
            time /= 24;
            unsigned long long days = time;
        }
    
}
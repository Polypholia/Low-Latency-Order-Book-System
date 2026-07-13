#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 10000
#define UNITS 5

struct Order askLoop(char *askStr, char *bidStr);
struct Order bidLoop(char *bidStr);
struct Order findTime(char *timeStr);

struct Order {
    //Time in Milliseconds -> seconds -> ... -> days
    unsigned long long unixTime[UNITS];
    double *askPrice;
    double *askQuantity;
    int *askOrderCount;
    int *bidOrderCount;
    double *bidPrice;
    double *bidQuantity;

};

int main(void){
    FILE *filePtr = fopen("SOLaskBid.txt", "r");
    char arr[MAX_SIZE];
    if(filePtr == NULL){
        printf("FILE NOT READ");
        return 1;
    }
    //i iterator for testing. 
    int i = 0;
    //////
    while(fgets(arr, MAX_SIZE, filePtr) && i < 2){
        struct Order mainOrder;
        int length = strlen(arr);
        /////////////////////////Find time
        char *timeStr = strstr(arr,"\"ts\":");
        mainOrder = findTime(timeStr);

        /////////////////////FINDS BIDS/ASKS NUMBERS///////////////////////////////////
        //Returns pointer to first character. 
        char *askStr = strstr(arr, "\"asks\":[[");
        char *bidStr = strstr(arr, "\"bids\":[[");
        if(askStr != NULL){
            printf("Hello world we are not null");
            //terate infront of askStr by 8 so we start at [
            askStr += 8;
        }
        struct Order askOrder = askLoop(askStr, bidStr);
        if(bidStr != NULL){
            printf("Hello world we are not null");
            //terate infront of askStr by 9. 
            bidStr += 8;
        }
        struct Order bidOrder = bidLoop(bidStr);

        mainOrder.askPrice = askOrder.askPrice;
        mainOrder.askQuantity = askOrder.askQuantity;
        mainOrder.askOrderCount = askOrder.askOrderCount;
        mainOrder.bidPrice = bidOrder.bidPrice;
        mainOrder.bidQuantity = bidOrder.bidQuantity;
        mainOrder.bidOrderCount = bidOrder.askOrderCount;
        // printf("The point is %p\n", mainOrder.bidPrice);
        /////////////
        i++;
        ////////////
    }
    
    fclose(filePtr);
    return 0;

}

struct Order askLoop(char *askStr, char *bidStr){
    struct Order order;
    int j = 0;
    while(
            askStr != NULL && askStr < bidStr
        ){
            order.askPrice = malloc(100 * sizeof(double));
            order.askQuantity = malloc(100 * sizeof(double));
            order.askOrderCount = malloc(100 * sizeof(int));

            //askStr MUST START from [
            if(sscanf(askStr, " [\"%lf\",\"%lf\",\"%d\"]", &order.askPrice[j], &order.askQuantity[j], &order.askOrderCount[j]) == 3 ){
                // printf("The ask price is %lf\n", order.askPrice[j]);
                // printf("The ask quantity is %lf\n", order.askQuantity[j]);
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
            j++;
    }
    
    return order;
}


struct Order bidLoop(char *bidStr){
    struct Order order;
    order.bidPrice = malloc(100 * sizeof(double));
    order.bidQuantity = malloc(100 * sizeof(double));
    order.bidOrderCount = malloc(100 * sizeof(int));
    int j = 0;
    while(
        bidStr != NULL
    ){
        if(sscanf(bidStr, " [\"%lf\",\"%lf\",\"%d\"]", &order.bidPrice[j], &order.bidQuantity[j], &order.bidOrderCount[j]) == 3 ){
            // printf("The bid price is %lf\n", order.bidPrice[j]);
            // printf("The bid quantity is %lf\n", order.bidQuantity[j]);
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
        j++;
    }
    printf("The old point is %p\n", order.bidPrice);
    return order;
}

struct Order findTime(char *timeStr){
    struct Order order;
        if(timeStr != NULL){
        timeStr += 5;
    }
    unsigned long long input;
    ///Change  unixTime to an array. 
    if(sscanf(timeStr, " \"%llu\"", &input) == 1){
        // printf("The time is %lu\n", order.unixTime);
        unsigned long long time = input;
    
        time = time % (31557600000); //No. of milliseconds in a year
        printf("The actual time is %llu\n", time);
        //milli
        order.unixTime[0] = time % 1000;
        time /= 1000;
        //seconds
        order.unixTime[1] = time % 60;
        time /= 60;
        //min
        order.unixTime[2] = time % 60;
        time /= 60;
        //hr
        order.unixTime[3] = time % 24;
        time /= 24;
        //day
        order.unixTime[4] = time;
    }
    printf("The proper time is %llu", order.unixTime[2]);
    // memcpy(order.unixTime, timeArr, sizeof(timeArr));
    return order;

}
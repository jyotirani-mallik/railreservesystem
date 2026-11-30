#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define  MAX_Trains 100
#define MAX_Bookings 500
#define Train_file "train.data"
#define Booking_file "Booking.data"
struct Train {
   int Train_No;
   char Train_Name[50];
   char Source[30];
   char Destination[30];
   int Total_seats;
   float fare;
};
struct passenger {
    int pnr;
    char Name[50];
    int age;
    int Train_No;
    int seat_no;
    float fare;
    int status;
};
struct Train trains[MAX_Trains];
struct passenger bookings[MAX_Bookings];

int trainCount=0;
int bookingCount=0;

//function declarations
void loadData();
void saveTrains();
void saveBooking();
void adminlogin();
void addTrain();
void displayTrains();
void searchTrain();
void bookTicket();
void cancelTicket();
void checkPNR();
void displayBookings();
int findTrain(int Train_No);
int getAvailableSeats(int Train_No);
int generatePNR();
int readInt(const char message[]);
float readFloat(const char message[]);
void readString(const char message[], char value[], int size);
int readInt (const char message[]){
    char input[100];
    int value;
    char extra;
    while(1){
        printf("%s", message);
        if(fgets(input, sizeof(input),stdin) == NULL)
            return 0;
        if(sscanf(input, "%d %c", &value, &extra) == 1)
            return value;
        printf("Invalid input! Please Enter a number.\n");
    }
}
float readFloat(const char message[]){
    char input[100];
    float value;
    char extra;
    while(1){
        printf("%s", message);
        if(fgets(input, sizeof(input), stdin) == NULL)
            return 0;
        if(sscanf(input, "%f %c", &value, &extra) == 1)
            return value;
        printf("Invalid input! Please Enter a valid amount.\n");
    }
}
//Read string
void readString(const char message[], char value[], int size){
    printf("%s", message);
    if(fgets(value, size, stdin) == NULL){
        value[0]='\0';
        return ;
    }
    value[strcspn(value, "\n")] = '\0';
}
void loadData(){
    FILE *fp;
    fp =fopen(Train_file, "rb");
    if (fp!=NULL){
        trainCount = (int)fread(trains, sizeof(struct Train),MAX_Trains, fp);
        fclose(fp);
    }
    fp = fopen(Booking_file,"rb");
    if(fp!= NULL){
        bookingCount =(int)fread(bookings, sizeof(struct passenger),MAX_Bookings, fp);
        fclose(fp);
    }
}
//save Train
void saveTrains(){
    FILE *fp;
    fp=fopen(Train_file, "wb");
    if(fp == NULL){
        printf("Error saving trains records!\n");
        return;
    }
    fwrite(trains, sizeof(struct Train), trainCount, fp);
    fclose(fp);
}
//save Booking
void saveBooking(){
    FILE *fp;
    fp=fopen(Booking_file, "wb");
    if(fp == NULL){
        printf("Error saving Booking records!\n");
        return;
    }
    fwrite(bookings, sizeof(struct passenger),bookingCount,fp);
    fclose(fp);
}
//searching train
int findTrain(int Train_No){
    int i;
    for(i=0; i< trainCount; i++){
        if(trains[i].Train_No == Train_No)
        return i;
    }
    return -1;
}
// calculate Available seats
int getAvailableSeats(int Train_No){
    int i,booked=0;
    int  index=findTrain(Train_No);
    if(index ==-1)
        return 0;
    for (i=0; i<bookingCount; i++){
        if(bookings[i].Train_No == Train_No && bookings[i].status == 1){
            booked++;
        }
    }
    return trains[index].Total_seats-booked;
}
// seat number
int generateSeatNumber(int Train_No){
    int seat,i,occupied;
    int index= findTrain(Train_No);
    if (index ==-1)
        return -1;
    for(seat =1; seat <= trains[index].Total_seats; seat++){
        occupied =0;
        for(i=0; i< bookingCount; i++){
            if(bookings[i].Train_No == Train_No && bookings[i].seat_no == seat && bookings[i].status == 1){
                occupied =1;
                break;
            }
        }
        if(occupied == 0)
            return seat;
    }
    return -1;
}
//Generate PNR
int generatePNR(){
    int i,maxPNR=1000;
    for(i=0;i < bookingCount; i++){
        if(bookings[i].pnr > maxPNR)
            maxPNR = bookings[i].pnr;
    }
    return maxPNR +1;
}
//ADMIN LOGIN
void adminlogin(){
    char password[30];
    readString("Enter admin password:",password,sizeof(password));
    if(strcmp(password, "1234") == 0){
        printf("\nAdmoin login successfully!\n");
        addTrain();
    }
    else
    {
        printf("\nIncorrect password!\n");
    }
}
//addnewTrain
void addTrain(){
    int number;
    if(trainCount >= MAX_Trains){
        printf("\nTrain storage is full\n");
        return;
    }
    printf("=============== ADD NEW TRAIN ================\n");
    number = readInt("Enter train number:");
    if(number <= 0 || findTrain(number)!= -1){
        printf("Invalid or Duplicate Train number!\n");
        return;
    }
    trains[trainCount].Train_No = number;
    readString("Enter train name:", trains[trainCount].Train_Name,50);
    readString("Enter source station:",trains[trainCount].Source,30);
    readString("Enter destination station:",trains[trainCount].Destination,30);
    trains[trainCount].Total_seats = readInt("Enter total seats:");
    if(trains[trainCount].Total_seats <= 0){
        printf("Seats must be be greater than zero!\n");
        return;
    }
    trains[trainCount].fare =readFloat("Enter ticket fare:");
    if(trains[trainCount].fare < 0){
        printf("Fare cannot be negative!\n");
        return;

    }
    trainCount++;
    saveTrains();
    printf("\n Train added succesfully!\n");
}
//display all available train
void displayTrains(){
    int  i;
    printf("=========Trains Details ==========\n");
    if (trainCount == 0){
        printf("No trains available.\n");
        return;
    }
    printf("%-10s %-20s %-15s %-15s %-10s %-10s\n","Number","Train Name", "Source","Destination", "Seats","Fare");
    for(i =0; i < trainCount; i++){
        printf("%-10d %-20s %-15s %-15s %-10d %.2f\n",trains[i].Train_No,trains[i].Train_Name,trains[i].Source,trains[i].Destination,getAvailableSeats(trains[i].Train_No),trains[i].fare);
    }
}
//search Train
void searchTrain(){
    char Source[30],Destination[30];
    int i, found=0;
    printf("\n======== Search Trains ==========\n");
    readString("Enter source station: ", Source, sizeof(Source));
    readString("Enter destination station:", Destination,sizeof(Destination));
    for(i =0; i <trainCount; i++){
        if(strcmp(trains[i].Source,Source) == 0 && strcmp(trains[i].Destination,Destination) == 0){
            printf("\nTrain Number    : %d", trains[i].Train_No);
            printf("\nTrain Name      :%s", trains[i].Train_Name);
            printf("\nSource          :%s", trains[i].Source);
            printf("\nDestination     :%s",trains[i].Destination);
            printf("\nAvailable Seats : %d", getAvailableSeats(trains[i].Train_No));
            printf("\nFare            :Rs. %.2f\n", trains[i].fare);
            found =1;
        }
    }
    if(!found)
        printf("\nNo train found for this route.\n");
}
//Book Ticket
void bookTicket(){
    int Train_No,index,seat_no;
    if(bookingCount >= MAX_Bookings){
        printf("\nBooking storage is full!\n");
        return;
    }
    printf("\n============ Ticket Booking ============\n");
    Train_No = readInt("Enter train number: ");
    index = findTrain(Train_No);//it check whether train is exit or not
    if(index == -1){
        printf("\n Train not found!\n");
        return;
    }
    if(getAvailableSeats(Train_No) <= 0){
        printf("\n Sorry ! No seats Available.\n");
        return;
    }
    seat_no=generateSeatNumber(Train_No);
    if(seat_no ==-1){
        printf("\nNo  seats available.\n");
        return;
    }
    bookings[bookingCount].pnr = generatePNR();
    readString("Enter passenger Name:", bookings[bookingCount].Name,50);
    if(strlen(bookings[bookingCount].Name)  == 0){
        printf("Passenger name cannot be empty!\n");
        return;
    }
    bookings[bookingCount].age=readInt("Enter passenger age:");
    if(bookings[bookingCount].age <=0 || bookings[bookingCount].age >120){
        printf("Invalid age!\n");
        return;
    }
    bookings[bookingCount].Train_No=Train_No;
    bookings[bookingCount].seat_no=seat_no;
    bookings[bookingCount].fare=trains[index].fare;
    bookings[bookingCount].status=1;
    printf("\n============= Booking Confirmed ============\n");
    printf("PNR Number  :%d\n",bookings[bookingCount].pnr);
    printf("Passenger    :%s\n",bookings[bookingCount].Name);
    printf("Train :%s\n",trains[index].Train_Name);
    printf("Seat No :%d\n",seat_no);
    printf("Fare :Rs. %.2f\n",bookings[bookingCount].fare);
    printf("Status :confirmed\n");
    bookingCount++;
    saveBooking();
}
//cancel Ticket
void cancelTicket(){
    int pnr,i;
    printf("\n=========== Ticket Cancellation =============\n");
    pnr= readInt("Enter PNR number:");
    for(i=0; i <bookingCount; i++){
        if(bookings[i].pnr == pnr){
            if(bookings[i].status == 0){
                printf("\nTicket is already cancelled!\n");
                return;
            }
            bookings[i].status =0;
            saveBooking();
            printf("\nTicket cancelled successfully!\n");
            printf("PNR Number :%d\n",pnr);
            return;
        }
    }
    printf("\n PNR number is not found!\n");
}
//check Pnr
void checkPNR(){
    int pnr, i,index;
    printf("\n========== PNR STATUS ===========\n");
    pnr=readInt("Enter PNR number:");
    for(i =0; i<bookingCount; i++){
        if(bookings[i].pnr == pnr){
            index=findTrain(bookings[i].Train_No);
            printf("\nPNR Number:%d\n",bookings[i].pnr);
            printf("Passenger :%s\n",bookings[i].Name);
            printf("Age :%d\n",bookings[i].age);
            printf("Train_No :%d\n",bookings[i].Train_No);
            if(index != -1)
                printf("Train Name:%s\n",trains[index].Train_Name);
                printf("Seat No. :%d\n",bookings[i].seat_no);
                printf("Fare :rs. %.2f\n",bookings[i].fare);
                if(bookings[i].status == 1)
                    printf("Status :Confirmed\n");
                else
                    printf("Status :Cancelled\n");
                return;

        } 
    }
    printf("\n PNR number not found!\n");
}
//Display Booking History
void displayBookings(){
    int i;
    printf("\n============= BOOKING HISTORY ===============\n");
    if(bookingCount == 0){
        printf("No bookings available.\n");
        return;
    }
    printf("%-10s %-20s %-10s %-10s %-12s\n", "PNR","Passenger", "Train no","Seat no","Status");
    for(i =0; i<bookingCount; i++){
        printf("%-10d %-20s %-10d %-10d %-12s\n", bookings[i].pnr,bookings[i].Name,bookings[i].Train_No,bookings[i].seat_no,bookings[i].status == 1 ?"Confirmed": "Cancelled");
    }
}
//main function
int main()
{
    int choice;
    loadData();
    printf("\n");
    printf("=========================================\n");
    printf("    RAILWAY RESERVATION SYSTEM\n");
    printf("==========================================\n");
    do{
        printf("\n*********** MAIN MENU ***********\n");
        printf("1.Admin Login/ Add Train\n");
        printf("2.Diplay All Trains\n");
        printf("3.Search Train\n");
        printf("4.Book Ticket\n");
        printf("5.Cancel Ticket\n");
        printf("6.Check PNR Status\n");
        printf("7.Display All Bookings\n");
        printf("8.exit\n");
        choice =readInt("\nEnter your choice: ");
        switch(choice){
            case 1:
                adminlogin();
                break;
            case 2:
                displayTrains();
                break;
            case 3:
                searchTrain();
                break;
            case 4:
                bookTicket();
                break;
            case 5:
                cancelTicket();
                break;
            case 6:
                checkPNR();
                break;
            case 7:
                displayBookings();
                break;
            case 8:
                printf("\nThank You for using Railway Reservation Station!\n");
                break;
            default :
                printf("\nInvalid choice! Please try again.\n");
        }       

    }while(choice !=8);
    return 0;
}

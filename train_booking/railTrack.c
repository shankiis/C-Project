#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_ATTEMPTS 5
#define MAX_LOGIN_ATTEMPTS 3
#define WAIT_TIME 300 // 5 minutes in seconds
#define MAX_TRAINS 10
#define MAX_SEATS 50
#define MAX_BOOKINGS 100

// Data structures
typedef struct {
    int train_number;
    char train_name[50];
    char source[30];
    char destination[30];
    int total_seats;
    int available_seats;
} Train;

typedef struct {
    int booking_id;
    char username[100];
    int train_number;
    char date[11]; // YYYY-MM-DD
    int seat_numbers[MAX_SEATS];
    int num_seats;
    char passenger_names[MAX_SEATS][100];
    int passenger_ages[MAX_SEATS];
    char passenger_genders[MAX_SEATS][10];
} Booking;

// Global variables
Train trains[MAX_TRAINS];
Booking bookings[MAX_BOOKINGS];
int num_trains = 0;
int num_bookings = 0;

// UI functions (unchanged from your excellent implementation)
void print_header() {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║   ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⣀⣀⣀⣀⣀⣀⡀                   ⠀║\n");
    printf("║⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣤⣶⣿⣛⢽⡍⠉⠉⠉⠛⠻⢭⡉⠉⣉⡭⠿⠉⠉⠉⠉⠉⠉⠁⠀⠀⠈⠁⠀                       ║\n");
    printf("║⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣠⢶⣿⣟⡿⢿⡿⠋⠑⡇⠀⠀⠀⢀⣠⠤⠟⣏⠁⠀⠀⠀⠀⠀⠀⣀⠀⠀⠀⠀⢀⠀                      ⠀║\n");
    printf("║⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣠⡾⢯⣄⣀⣀⠀⠉⠉⠀⢀⡜⣀⡤⠖⠚⠉⠀⠀⠀⡟⠀⠀⠀⠀⠀⢀⣀⣿⠤⣴⡦⣾⣿⠆                     ⠀║\n");
    printf("║⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⡴⣿⡿⡶⠂⡄⠈⠉⠉⢙⣶⣶⣿⠯⠥⠒⠒⠒⠒⠲⢤⣤⣇⣤⣤⣴⣾⣿⣿⣿⡇⠰⣿⡇⠿⠛⠀⠀                     ║\n");
    printf("║⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣤⣾⣽⠟⠁⡴⠁⡜⠀⣠⣴⣾⡿⠟⠋⢀⡤⠀⢠⠊⠀⢀⣴⣿⠟⠁⣿⣿⣿⢿⣿⠿⠽⠃⡂⠁⢀⡠⢔⣺⡧                     ║\n");
    printf("║⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣴⣿⣿⡽⠁⠀⠘⣁⣴⣷⣿⠿⠛⠉⠀⣀⣠⠮⠤⠖⠒⠒⠒⣺⠋⠛⠒⠒⠛⠛⠋⣉⡀⠄⢂⡡⠔⣂⡥⠖⠋⠁⠀                     ║\n");
    printf("║⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣠⣾⠟⠉⠙⠛⣉⡩⣶⣿⡿⠟⠋⠁⣀⠤⠒⠉⠁⠀⠀⠀⠀⠀⣠⠞⠁⠀⠀⠀⣀⡤⠒⢉⡡⠔⢊⣡⠴⠊⠉⠀⠀⠀⠀                      ║\n");
    printf("║⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡴⢿⣟⠁⢀⣠⢴⣪⣷⠟⠋⢁⣠⠤⠚⠉⠀⠀⠀⠀⠀⠀⠀⠀⣠⠞⠁⣀⡤⠔⠚⢉⡠⠔⠊⣁⡤⠖⠋⠀⠀⠀⠀⠀⠀⠀⠀                     ⠀║\n");
    printf("║⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣶⠋⠁⠀⠈⢉⣭⡶⠟⢉⣠⠴⠚⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⡾⠵⠒⠉⢁⡠⠔⠊⢁⣠⠴⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀                     ⠀║\n");
    printf("║⠀⠀⠀⠀⠀⠀⠀⠀⣴⡞⠁⠙⠳⠤⣤⠾⠛⢉⠤⠖⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⢤⡶⠛⠁⢀⣠⢴⣻⣿⣤⡤⠞⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀                     ⠀║\n");
    printf("║⠀⠀⠀⠀⠀⠀⣴⢿⡁⠙⠦⠤⠔⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⠤⠒⠊⢁⡴⢋⣠⠔⣚⣭⣶⣿⡿⠟⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀                     ║\n");
    printf("║⠀⠀⠀⠀⢀⡼⠃⠀⠉⠳⣄⠀⠀⠀⠀⣀⡤⠒⠀⠀⢀⣀⠤⠖⠊⠉⠀⠀⢀⣠⣾⢛⣡⣶⣟⣿⠷⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀                     ║\n");
    printf("║⠀⠀⠀⠀⡾⠁⠀⠀⠀⠀⠘⡆⣠⠴⠋⠁⣀⠤⠖⠊⠉⠀⠀⠀⣀⡤⠔⠊⠉⠀⡽⣿⡯⠗⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀                     ⠀║\n");
    printf("║⠀⠀⠀⣼⠁⠀⠀⢀⣠⠴⠚⢧⠠⠔⠚⠉⠀⠀⠀⢀⡠⠴⠒⠉⠀⠀⢀⣠⣴⡿⠛⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀WELCOME TO MY IRCTC...              ║\n");
    printf("║⠀⠀⠀⢿⠀⠰⠚⠉⠀⠀⠀⢸⠀⠀⢀⣀⠤⠖⠋⠁⠀⢀⣀⠤⠖⣻⠟⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀ THE LIFELINE OF THE NATION...❤︎₊⠀║\n");
    printf("║⠀⠀⠀⣈⣧⣄⡀⢀⣀⣀⡤⣾⠒⢊⣉⣀⣠⣤⣶⡲⠞⢉⡠⠖⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀       ⠀⠀⠀⠀⠀⠀⠀⠀                     ⠀║\n");
    printf("║⠀⣠⣤⡶⠟⢛⣡⠤⠋⠉⠉⠉⠉⠉⢉⣠⣴⡿⠛⣉⡤⠚⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀BOOK YOUR TICKETS WHEREVER         ⠀║\n");
    printf("║⠐⠋⠡⠔⠊⠉⠀⠀⠀⠀⠀⠀⣠⠴⣺⠝⠊⣡⠴⠊⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀YOUR HEART SAYS...❤︎₊     ⠀║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════════════╝\n");
    printf("\n");
}

void print_box_top() {
    printf("╔══════════════════════════════════════════════════════════════════════════════════╗\n");
}

void print_box_bottom() {
    printf("╚══════════════════════════════════════════════════════════════════════════════════╝\n");
}

void print_box_middle(const char *text) {
    printf("║ %-76s     ║\n", text);
}

void print_box_divider() {
    printf("╠══════════════════════════════════════════════════════════════════════════════════╣\n");
}

void print_menu_option(int num, const char *text) {
    printf("║ %d. %-73s     ║\n", num, text);
}

void print_menu_option_char(char c, const char *text) {
    printf("║ %c. %-73s     ║\n", c, text);
}

void print_input_prompt(const char *prompt) {
    printf("║ %-76s     ║\n", prompt);
    printf("║ > ");
}

void print_error(const char *error) {
    printf("║ \033[31mERROR: %-68s\033[0m ║\n", error);
}

void print_success(const char *message) {
    printf("║ \033[32mSUCCESS: %-66s\033[0m      ║\n", message);
}

void print_warning(const char *warning) {
    printf("║ \033[33mWARNING: %-65s\033[0m      ║\n", warning);
}

void print_info(const char *info) {
    printf("║ \033[34mINFO: %-69s\033[0m ║\n", info);
}

void clear_screen() {
    printf("\033[H\033[J");
}

void print_loading_bar(int seconds) {
    printf("║ ");
    for (int i = 0; i < 60; i++) {
        if(i<12)
            printf("\033[31m▓\033[0m");
        else if(i<24)
            printf("\033[33m▓\033[0m");
        else if(i<36)
            printf("\033[35m▓\033[0m");
        else if(i<48)
            printf("\033[36m▓\033[0m");
        else
            printf("\033[32m▓\033[0m");
        fflush(stdout);
        usleep(seconds * 100000 / 4);
    }
    printf(" %-20s║\n", "Complete!");
}

void print_current_time() {
    time_t now;
    time(&now);
    char time_str[50];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", localtime(&now));
    printf("║ Current time: %-63s    ║\n", time_str);
}

// Function to validate password
int validate_password(const char *password) {
    int len = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    if (len < 8) {
	printf("not 8 characters...!");
        return 0;
    }

    for (int i = 0; i < len; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (ispunct(password[i])) has_special = 1;
    }

    return (has_upper && has_lower && has_digit && has_special);
}

// Function to check if username exists
int username_exists(const char *username) {
    FILE *file = fopen("usr_logins.txt", "r");
    if (file == NULL) {
        return 0;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char stored_username[100];
        sscanf(line, "%[^,],", stored_username);
        if (strcmp(stored_username, username) == 0) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

// Function to initialize sample train data
void initialize_trains() {
    // Sample train data
    trains[0] = (Train){12301, "Rajdhani Express", "Delhi", "Mumbai", 100, 100};
    trains[1] = (Train){12302, "Shatabdi Express", "Bangalore", "Chennai", 80, 80};
    trains[2] = (Train){12303, "Duronto Express", "Kolkata", "Delhi", 120, 120};
    trains[3] = (Train){12304, "Garib Rath", "Mumbai", "Goa", 90, 90};
    trains[4] = (Train){12305, "Jan Shatabdi", "Hyderabad", "Bangalore", 70, 70};
    num_trains = 5;
}

// Function to display all available trains
void display_trains() {
    clear_screen();
    print_header();
    print_box_top();
    print_box_middle("                      AVAILABLE TRAINS");
    print_box_divider();
    printf("║ %-10s  %-20s  %-15s  %-15s  %-10s ║\n", 
           "Number", "Name", "Source", "Destination", "Seats");
    print_box_divider();
    
    for (int i = 0; i < num_trains; i++) {
        printf("║ %-10d  %-20s  %-15s  %-15s  %-10d ║\n", 
               trains[i].train_number, 
               trains[i].train_name, 
               trains[i].source, 
               trains[i].destination, 
               trains[i].available_seats);
    }
    
    print_box_divider();
    print_input_prompt("Press Enter to continue...");
    getchar();
}

// Function to book tickets
void book_ticket(const char *username) {
    clear_screen();
    print_header();
    print_box_top();
    print_box_middle("                      BOOK TICKET");
    print_box_divider();
    
    // Display available trains
    printf("║ %-10s %-20s %-15s %-15s %-10s ║\n", 
           "Number", "Name", "Source", "Destination", "Seats");
    print_box_divider();
    
    for (int i = 0; i < num_trains; i++) {
        printf("║ %-10d %-20s %-15s %-15s %-10d ║\n", 
               trains[i].train_number, 
               trains[i].train_name, 
               trains[i].source, 
               trains[i].destination, 
               trains[i].available_seats);
    }
    
    print_box_divider();
    
    int train_num, num_seats;
    char date[11];
    
    // Get train number
    print_input_prompt("Enter train number:");
    scanf("%d", &train_num);
    while (getchar() != '\n');
    
    // Validate train number
    int train_index = -1;
    for (int i = 0; i < num_trains; i++) {
        if (trains[i].train_number == train_num) {
            train_index = i;
            break;
        }
    }
    
    if (train_index == -1) {
        print_error("Invalid train number!");
        print_box_divider();
        print_input_prompt("Press Enter to continue...");
        getchar();
        return;
    }
    
    // Get journey date
    print_input_prompt("Enter date of journey (YYYY-MM-DD):");
    fgets(date, sizeof(date), stdin);
    date[strcspn(date, "\n")] = '\0';
    
    // Validate date (simple check)
    if (strlen(date) != 10 || date[4] != '-' || date[7] != '-') {
        print_error("Invalid date format! Use YYYY-MM-DD");
        print_box_divider();
        print_input_prompt("Press Enter to continue...");
        getchar();
        return;
    }
    
    // Get number of seats
    print_input_prompt("Enter number of seats to book:");
    scanf("%d", &num_seats);
    while (getchar() != '\n');
    
    // Check seat availability
    if (num_seats <= 0) {
        print_error("Number of seats must be positive!");
        print_box_divider();
        print_input_prompt("Press Enter to continue...");
        getchar();
        return;
    }
    
    if (num_seats > trains[train_index].available_seats) {
        char msg[100];
        sprintf(msg, "Only %d seats available!", trains[train_index].available_seats);
        print_error(msg);
        print_box_divider();
        print_input_prompt("Press Enter to continue...");
        getchar();
        return;
    }
    
    // Get passenger details
    Booking new_booking;
    new_booking.booking_id = num_bookings + 1;
    strcpy(new_booking.username, username);
    new_booking.train_number = train_num;
    strcpy(new_booking.date, date);
    new_booking.num_seats = num_seats;
    
    for (int i = 0; i < num_seats; i++) {
        clear_screen();
        print_header();
        print_box_top();
        print_box_middle("                      PASSENGER DETAILS");
        print_box_divider();
        
        char prompt[100];
        sprintf(prompt, "Enter name for passenger %d:", i+1);
        print_input_prompt(prompt);
        fgets(new_booking.passenger_names[i], sizeof(new_booking.passenger_names[i]), stdin);
        new_booking.passenger_names[i][strcspn(new_booking.passenger_names[i], "\n")] = '\0';
        
        print_input_prompt("Enter age:");
        scanf("%d", &new_booking.passenger_ages[i]);
        while (getchar() != '\n');
        
        print_input_prompt("Enter gender (male/female):");
        fgets(new_booking.passenger_genders[i], sizeof(new_booking.passenger_genders[i]), stdin);
        new_booking.passenger_genders[i][strcspn(new_booking.passenger_genders[i], "\n")] = '\0';
        
        // Assign seat number
        new_booking.seat_numbers[i] = trains[train_index].total_seats - trains[train_index].available_seats + i + 1;
    }
    
    // Update train availability
    trains[train_index].available_seats -= num_seats;
    
    // Add to bookings
    bookings[num_bookings++] = new_booking;
    
    // Show booking confirmation
    clear_screen();
    print_header();
    print_box_top();
    print_box_middle("                      BOOKING CONFIRMATION");
    print_box_divider();
    //printf("║ %-20s: %-55s ║\n", "Booking ID", new_booking.booking_id);
    printf("║ %-20s: %-55d ║\n", "Booking ID", new_booking.booking_id);
    printf("║ %-20s: %-55s ║\n", "Train", trains[train_index].train_name);
    //printf("║ %-20s: %-55s ║\n", "Train Number", train_num);
    printf("║ %-20s: %-55d ║\n", "Train Number", train_num);
    printf("║ %-20s: %-55s ║\n", "Date of Journey", date);
    //printf("║ %-20s: %-55s ║\n", "Number of Seats", num_seats);
    printf("║ %-20s: %-55d ║\n", "Number of Seats", num_seats);
    print_box_divider();
    
    for (int i = 0; i < num_seats; i++) {
        printf("║ Passenger %-2d: %-20s Age: %-3d Gender: %-6s Seat: %-3d ║\n", 
               i+1, 
               new_booking.passenger_names[i], 
               new_booking.passenger_ages[i], 
               new_booking.passenger_genders[i], 
               new_booking.seat_numbers[i]);
    }
    
    print_box_divider();
    print_success("Booking successful!");
    print_box_divider();
    print_input_prompt("Press Enter to continue...");
    getchar();
}

// Function to cancel ticket
void cancel_ticket(const char *username) {
    clear_screen();
    print_header();
    print_box_top();
    print_box_middle("                      CANCEL TICKET");
    print_box_divider();
    
    // Show user's bookings
    int user_bookings[MAX_BOOKINGS];
    int num_user_bookings = 0;
    
    for (int i = 0; i < num_bookings; i++) {
        if (strcmp(bookings[i].username, username) == 0) {
            user_bookings[num_user_bookings++] = i;
        }
    }
    
    if (num_user_bookings == 0) {
        print_error("No bookings found for this user!");
        print_box_divider();
        print_input_prompt("Press Enter to continue...");
        getchar();
        return;
    }
    
    printf("║ %-10s %-15s %-15s %-10s ║\n", 
           "Booking ID", "Train Number", "Date", "Seats");
    print_box_divider();
    
    for (int i = 0; i < num_user_bookings; i++) {
        int idx = user_bookings[i];
        printf("║ %-10d %-15d %-15s %-10d ║\n", 
               bookings[idx].booking_id, 
               bookings[idx].train_number, 
               bookings[idx].date, 
               bookings[idx].num_seats);
    }
    
    print_box_divider();
    
    int booking_id;
    print_input_prompt("Enter Booking ID to cancel:");
    scanf("%d", &booking_id);
    while (getchar() != '\n');
    
    // Find the booking
    int booking_index = -1;
    for (int i = 0; i < num_bookings; i++) {
        if (bookings[i].booking_id == booking_id && strcmp(bookings[i].username, username) == 0) {
            booking_index = i;
            break;
        }
    }
    
    if (booking_index == -1) {
        print_error("Invalid Booking ID or not your booking!");
        print_box_divider();
        print_input_prompt("Press Enter to continue...");
        getchar();
        return;
    }
    
    // Find the train
    int train_index = -1;
    for (int i = 0; i < num_trains; i++) {
        if (trains[i].train_number == bookings[booking_index].train_number) {
            train_index = i;
            break;
        }
    }
    
    if (train_index == -1) {
        print_error("Train not found!");
        print_box_divider();
        print_input_prompt("Press Enter to continue...");
        getchar();
        return;
    }
    
    // Update train availability
    trains[train_index].available_seats += bookings[booking_index].num_seats;
    
    // Remove booking (shift array)
    for (int i = booking_index; i < num_bookings - 1; i++) {
        bookings[i] = bookings[i + 1];
    }
    num_bookings--;
    
    print_success("Booking cancelled successfully!");
    print_box_divider();
    print_input_prompt("Press Enter to continue...");
    getchar();
}

// Function to view booking details
void view_bookings(const char *username) {
    clear_screen();
    print_header();
    print_box_top();
    print_box_middle("                      YOUR BOOKINGS");
    print_box_divider();
    
    int found = 0;
    
    for (int i = 0; i < num_bookings; i++) {
        if (strcmp(bookings[i].username, username) == 0) {
            found = 1;
            
            // Find train details
            char train_name[50] = "Unknown";
            for (int j = 0; j < num_trains; j++) {
                if (trains[j].train_number == bookings[i].train_number) {
                    strcpy(train_name, trains[j].train_name);
                    break;
                }
            }
            
            printf("║ Booking ID: %-65d ║\n", bookings[i].booking_id);
            printf("║ Train: %-70s ║\n", train_name);
            printf("║ Train Number: %-62d ║\n", bookings[i].train_number);
            printf("║ Date: %-71s ║\n", bookings[i].date);
            printf("║ Number of Seats: %-60d ║\n", bookings[i].num_seats);
            print_box_divider();
            
            for (int j = 0; j < bookings[i].num_seats; j++) {
                printf("║ Passenger %-2d: %-20s Age: %-3d Gender: %-6s Seat: %-3d ║\n", 
                       j+1, 
                       bookings[i].passenger_names[j], 
                       bookings[i].passenger_ages[j], 
                       bookings[i].passenger_genders[j], 
                       bookings[i].seat_numbers[j]);
            }
            
            print_box_divider();
        }
    }
    
    if (!found) {
        print_error("No bookings found for this user!");
    }
    
    print_input_prompt("Press Enter to continue...");
    getchar();
}

// Function to sign up new user
void sign_up() {
    char username[100];
    char password[100];
    int attempts = 0;

    clear_screen();
    print_header();
    print_box_top();
    print_box_middle("                             SIGN UP");
    print_box_divider();

    // Get username
    while (1) {
        print_input_prompt("Enter username (or 'back' to return to menu):");
        fgets(username, sizeof(username), stdin);
        username[strcspn(username, "\n")] = '\0';

        if (strcmp(username, "back") == 0) {
            return;
        }

        if (username_exists(username)) {
            print_error("Username already exists. Please choose another.");
        } else if (strlen(username) < 4) {
            print_error("Username must be at least 4 characters long.");
        } else {
            break;
        }
    }

    // Get password
    while (attempts < MAX_ATTEMPTS) {
        print_input_prompt("Enter password (min 8 chars with upper, lower, digit, special):");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';

        if (strcmp(password, "back") == 0) {
            return;
        }

        if (validate_password(password)) {
            // Save to file
            FILE *file = fopen("usr_logins.txt", "a");
            if (file == NULL) {
                print_error("Could not open file for writing.");
                print_box_bottom();
                return;
            }
            fprintf(file, "%s,%s\n", username, password);
            fclose(file);

            print_success("Account created successfully!");
            print_box_divider();
            print_box_middle("Redirecting to main menu...");
            print_loading_bar(2);
            print_box_bottom();
            sleep(2);
            return;
        } else {
            attempts++;
            char msg[100];
            sprintf(msg, "Invalid password. Attempts left: %d", MAX_ATTEMPTS - attempts);
            print_error(msg);
        }
    }

    print_error("TIME OUT: Maximum attempts reached.");
    print_box_middle("Please try signing up again later.");
    print_box_bottom();
    sleep(3);
}

// Function to sign in existing user
void sign_in() {
    char username[100];
    char password[100];
    int attempts = 0;
    int found = 0;

    clear_screen();
    print_header();
    print_box_top();
    print_box_middle("                             SIGN IN");
    print_box_divider();

    while (attempts < MAX_LOGIN_ATTEMPTS && !found) {
        print_input_prompt("Enter username (or 'back' to return to menu):");
        fgets(username, sizeof(username), stdin);
        username[strcspn(username, "\n")] = '\0';

        if (strcmp(username, "back") == 0) {
            print_box_bottom();
            return;
        }

        print_input_prompt("Enter password:");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';

        if (strcmp(password, "back") == 0) {
            print_box_bottom();
            return;
        }

        FILE *file = fopen("usr_logins.txt", "r");
        if (file == NULL) {
            print_error("No users registered yet.");
            print_box_bottom();
            sleep(2);
            return;
        }

        char line[256];
        while (fgets(line, sizeof(line), file)) {
            char stored_username[100], stored_password[100];
            sscanf(line, "%[^,],%s", stored_username, stored_password);

            if (strcmp(username, stored_username) == 0 && strcmp(password, stored_password) == 0) {
                found = 1;
                break;
            }
        }
        fclose(file);

        if (found) {
            print_success("Login successful!");
            print_box_divider();
            print_box_middle("Loading user dashboard...");
            print_loading_bar(2);
            print_box_bottom();
            sleep(1);

            // User dashboard
            char choice;
            do {
                clear_screen();
                print_header();
                print_box_top();
                print_box_middle("                          TRAIN TICKET BOOKING");
                print_box_divider();
                print_current_time();
                print_box_middle("");
                print_box_middle("Welcome back!");
                print_box_middle(username);
                print_box_divider();
                print_menu_option_char('T', "View Available Trains");
                print_menu_option_char('R', "Reserve Ticket");
                print_menu_option_char('C', "Cancel Ticket");
                print_menu_option_char('B', "View Booking Details");
                print_menu_option_char('Q', "Logout");
                print_box_divider();
                print_input_prompt("Enter your choice (T/R/C/B/Q):");
                scanf(" %c", &choice);
                while (getchar() != '\n');

                switch (toupper(choice)) {
                    case 'T':
                        display_trains();
                        break;
                    case 'R':
                        book_ticket(username);
                        break;
                    case 'C':
                        cancel_ticket(username);
                        break;
                    case 'B':
                        view_bookings(username);
                        break;
                    case 'Q':
                        print_box_middle("Logging out...");
                        print_box_bottom();
                        sleep(1);
                        break;
                    default:
                        print_error("Invalid choice. Please try again.");
                        sleep(1);
                }
            } while (toupper(choice) != 'Q');

            return;
        } else {
            attempts++;
            char msg[100];
            sprintf(msg, "Invalid credentials. Attempts left: %d", MAX_LOGIN_ATTEMPTS - attempts);
            print_error(msg);
        }
    }

    if (!found) {
        print_error("You have reached max no. of attempts.");
        print_warning("Please wait for 5 mins to login again.");
        print_box_divider();
        print_box_middle("Waiting...");
        for (int i = WAIT_TIME; i > 0; i--) {
            char msg[100];
            sprintf(msg, "Time remaining: %d seconds", i);
            printf("║ %-76s ║\r", msg);
            fflush(stdout);
            sleep(1);
        }
        printf("\n");
        print_box_bottom();
    }
}

int main() {
    // Initialize sample train data
    initialize_trains();
    
    int choice;

    do {
        clear_screen();
        print_header();
        print_box_top();
        print_box_middle("                             MAIN MENU");
        print_box_divider();
        print_menu_option(1, "Sign Up (Create new account)");
        print_menu_option(2, "Sign In (Login to existing account)");
        print_menu_option(3, "Exit");
        print_box_divider();
        print_current_time();
        print_box_divider();
        print_input_prompt("Enter your choice (1-3):");
        scanf("%d", &choice);
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                sign_up();
                break;
            case 2:
                sign_in();
                break;
            case 3:
                clear_screen();
                print_header();
                print_box_top();
                print_box_middle("Thank you for using our system!");
                print_box_divider();
                print_box_middle("Exiting program...");
                print_loading_bar(2);
                print_box_bottom();
                break;
            default:
                clear_screen();
                print_header();
                print_box_top();
                print_error("Invalid choice. Please try again.");
                print_box_bottom();
                sleep(2);
        }
    } while (choice != 3);

    return 0;
}

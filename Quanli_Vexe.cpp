#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include<ctype.h>

#define MAX 100
#define MAX_TRIPS 300
#define MAX_TICKET 1000

typedef struct User{
    char username[30];
    char password[30];
    char fullName[50];
    char phone[15];
    int role;
} Users;

typedef struct Date{
    int day, month, year;
} Date;

typedef struct Location{
    char name[50];
    char address[100];
} Location;

typedef struct Trip{
    char tripID[20];
	struct Location departure;
    struct Location destination;
    struct Date h;               
    int totalSeats;
    int bookedSeats;
    int status;
} Trip;

typedef struct Passenger{
    char name[50];
    char phone[20];
} Passenger;

typedef struct Ticket{
    char ticketID[20];
    char tripID[20];
    struct Passenger passenger;
    int seatNumber;
    int price;
    int paymentStatus;
    struct Date bookingDate;
    int isLocked;
    int isCanceled;
} Ticket;

Users listUsers[MAX];
int n_users = 0;

Trip listTrips[MAX_TRIPS];
int n_trips = 0;

Ticket listTickets[MAX_TICKET];
int n_tickets = 0;
void menuManagement();
int login(const char username[], const char password[]);
int tripIDExisted(const char tripID[]);
int findTripIndex(const char tripID[]);
int findTicketID(const char ticketID[]);
int validateDay(int day, int month, int year);
int inputSeats(const char text[]);
void cleanInput(char s[], int size);
void addTrip();
void listTrip();
void updateTrip();
void bookTickets();
void ticketStatus();
void payTickets();
void lockTickets(); 
void revenueTicet();
int isValidPhone(const char phone[]);
int seatBooked(const char tripID[], int seat);
void generateTicketID(char out[]);
int page=1;
int itemsPerPage=3;

int displayTrips();
Date getToday();
int compareDate(Date a, Date b) {
    if (a.year != b.year){
    	return a.year - b.year;
	}
    if (a.month != b.month){
    	return a.month - b.month;
	}
    return a.day - b.day;
}
int isDateInRange(Date d, Date from, Date to) {
    if (compareDate(d, from) < 0) return 0;
    if (compareDate(d, to) > 0) return 0;
    return 1;
}
void reportRevenueAndStatistics(Ticket listTickets[], int n_tickets,Trip listTrips[] , int n_trips) {
    if (n_tickets == 0) {
        printf("Khong co du lieu ve!\n"); 
		getchar();
        return;
       
    }

    int type;
    printf("\n====== BAO CAO DOANH THU & THONG KE VE ======\n");
    printf("1. Tong doanh thu\n");
    printf("2. Thong ke theo tung chuyen xe\n");
    printf("3. Thong ke theo khoang thoi gian\n");
    printf("Chon loai bao cao: ");
    scanf("%d", &type);

    if (type < 1 || type > 3) {
        printf("Loai bao cao khong hop le!\n");
        return;
    }

    Date fromDate, toDate;
    int useDateFilter = 0;

    if (type == 1 || type == 3) {
        printf("\nBan co muon loc theo ngay? (1=Co, 0=Khong): ");
        scanf("%d", &useDateFilter);

        if (useDateFilter == 1) {
            printf("Nhap ngay bat dau (dd mm yyyy): ");
            scanf("%d %d %d", &fromDate.day, &fromDate.month, &fromDate.year);
            printf("Nhap ngay ket thuc (dd mm yyyy): ");
            scanf("%d %d %d", &toDate.day, &toDate.month, &toDate.year);

            if (compareDate(fromDate, toDate) > 0) {
                printf("Loi: fromDate > toDate!\n");
                return;
            }
        }
    }

    long revenue = 0;
    int totalPaid = 0;

    if (type == 1) {
        for (int i = 0; i < n_tickets; i++) {
            if (listTickets[i].paymentStatus == 1) {

                if (useDateFilter == 1) {
                    if (!isDateInRange(listTickets[i].bookingDate, fromDate, toDate)){
                    	continue;
					}
                }

                totalPaid++;
                revenue += listTickets[i].price;
            }
        }

        printf("\n=== BAO CAO DOANH THU ===\n");
        printf("So ve da thanh toan: %d\n", totalPaid);
        printf("Tong doanh thu: %ld VND\n", revenue);
        return;
    }

    if (type == 2) {
        printf("\n=== THONG KE THEO CHUYEN XE ===\n");
        printf("%-10s %-8s %-8s %-8s %-8s\n","TripID", "Total", "Paid", "Canceled", "Valid");
               

        for (int t = 0; t < n_trips; t++) {
            int total = 0, paid = 0, canceled = 0, valid = 0;

            for (int k = 0; k < n_tickets; k++) {
                if (strcmp(listTrips[t].tripID, listTickets[k].tripID) == 0) {
                    total++;

                    if (listTickets[k].isCanceled == 1){
                    	canceled++;
					}
                    if (listTickets[k].paymentStatus == 1){
                    	paid++;
					}
                    if (listTickets[k].isCanceled == 0){
                    	valid++;
					}
                }
            }

            printf("%-10s %-8d %-8d %-8d %-8d\n",listTrips[t].tripID, total, paid, canceled, valid);
        }
        return;
    }
    if (type == 3) {
        int total = 0, paid = 0, canceled = 0, valid = 0;

        printf("\n=== THONG KE VE THEO KHOANG THOI GIAN ===\n");

        for (int i = 0; i < n_tickets; i++) {
            if (!isDateInRange(listTickets[i].bookingDate, fromDate, toDate)){
            	continue;
			}
            total++;

            if (listTickets[i].paymentStatus == 1) {
                paid++;
                revenue += listTickets[i].price;
            }

            if (listTickets[i].isCanceled == 1){
            	canceled++;
			}
            if (listTickets[i].isCanceled == 0){
            	valid++;
			}
        }

        printf("Tong ve: %d\n", total);
        printf("Da thanh toan: %d\n", paid);
        printf("Da huy: %d\n", canceled);
        printf("Con hieu luc: %d\n", valid);
        printf("Doanh thu giai doan: %ld VND\n", revenue);
    }
}
int main() {
    strcpy(listUsers[0].username, "admin");
    strcpy(listUsers[0].password, "1234");
    n_users = 1;

    int choice;
    char username[30], password[30];
    while (1) {
        system("cls");
        printf("=========== DANG NHAP HE THONG ===========\n");
        printf("1. Dang nhap\n2. Thoat\n");
        printf("\n=========================================\n");
        printf("Moi chon:");
        scanf("%d",&choice);
        getchar();
        if (choice== 1) {
            printf("Username: ");
            cleanInput(username, sizeof(username));
            printf("Password: ");
            cleanInput(password, sizeof(password));
            if (login(username, password)) {
                menuManagement();
            } else {
                printf("Sai username hoac password!\n");
                getchar();
            }
        } else if (choice == 2) {
            printf("Cam on vi da den!\n");
            return 0;
        }
    }

    return 0;
}
void cleanInput(char s[], int size) {
	//tranh loi enter
    if (fgets(s, size, stdin) == NULL) {
        s[0] = '\0';
        return;
    }
    s[strcspn(s, "\n")] = '\0';
}

int inputSeats(const char text[]) {
	//kiem tra so ghe nhap vao
    char buf[64];
    int number;
    while (1) {
        printf("%s ", text);
        cleanInput(buf, sizeof(buf));
        if (strlen(buf) == 0) {
            printf("So ghe khong duoc de trong!\n");
            continue;
        }
        number = atoi(buf);
        if (number <= 0) {
            printf("Phai nhap mot so nguyen > 0. Nhap lai.\n");
            continue;
        }
        return number;
    }
}

int validateDay(int day,int month,int year){
	//kiem  tra ngay thang nam nhuan
	int success=1;
	if(month==1||month==3 || month==5 || month==7 || month==8 || month==10 || month==12){
		if(day<1 || day>31){
			success = 0;
			printf("\nNgay di khong hop le!");
		}
	}
	if(month==4 || month==6 || month==9 || month==11){
		if(day<1 || day>30){
			success = 0;
			printf("\nNgay di khong hop le!");
		}
	}
	if(month==2){
		if((year%4==0 && !year%100!=0) || year%400==0){
			if(day<1 || day>29){
				success = 0;
				printf("\nNgay di khong hop le!");
			}
		}else{
			if(day<1 || day>28){
				success = 0;
				printf("\nNgay di khong hop le!");
			}
		}
		
	}
	if(month<1 || month>12){
		success = 0;
		printf("\nThang di khong hop le!");
	}
	if(year<2025 ||year>2100){
		success = 0;
		printf("\nNam di khong hop le");
	}
	return success;
}

int tripIDExisted(const char tripID[]) {
	//kiem tra ID chuyen di trung nhau
    for (int i = 0; i < n_trips; i++) {
        if (strcmp(listTrips[i].tripID, tripID) == 0){
        	return 1;
		}
    }
    return 0;
}

int findTripIndex(const char tripID[]) {
	//tim chuyen di theo ID
    for (int i = 0; i < n_trips; i++) {
        if (strcmp(listTrips[i].tripID, tripID) == 0){
        	return i;
		}
    }
    return -1;
}

int findTicketID(const char ticketID[]){
	//tim ve theo ID
	for(int i=0;i<n_tickets;i++){
		if(strcmp(listTickets[i].ticketID,ticketID)==0){
			return i;
		}
	}
	return -1;
}

int isValidPhone(const char phone[]) {
	//kiem tra so dien thoai .tu 9->12 so.chi 0->9
    int len = strlen(phone);
    if (len < 9 || len > 12){
    	return 0;
	}
    for (int i = 0; i < len; i++) {
        if (phone[i] < '0' || phone[i] > '9'){
        	return 0;
		}
    }
    return 1;
}

int seatBooked(const char tripID[], int seat) {
	//Ghe da dang ki
    for (int i = 0; i < n_tickets; i++) {
        if (strcmp(listTickets[i].tripID, tripID) == 0 && listTickets[i].seatNumber == seat){
        	return 1;	
		}
    }
    return 0;
}

void generateTicketID(char out[]) {
	//ID tu dong so ve T000x
    sprintf(out, "T%04d", n_tickets + 1);
}

Date getToday() {
	//Goi ra thoi gian hien tai
    Date d;
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    d.day = t->tm_mday;
    d.month = t->tm_mon + 1;
    d.year = t->tm_year + 1900;
    return d;
}

int login(const char username[], const char password[]) {
	//dang nhap tai khoan 
    for (int i = 0; i < n_users; i++) {
        if (strcmp(listUsers[i].username, username) == 0 &&strcmp(listUsers[i].password, password) == 0){
        	return 1;	
		}
    }
    return 0;
}

void addTrip() {
	//them chuyen di 
    if (n_trips >= MAX_TRIPS) {
        printf("Khong the them. Vuot gioi han chuyen (%d)\n", MAX_TRIPS);
        getchar();
        return;
    }

    Trip newTrip;
    memset(&newTrip, 0, sizeof(Trip));

    printf("\n========= NHAP THONG TIN CHUYEN XE =========\n");
    while (1) {
        printf("Nhap ma chuyen xe: ");
        cleanInput(newTrip.tripID, sizeof(newTrip.tripID));
        if (strlen(newTrip.tripID) == 0) {
            printf("Ma chuyen xe khong duoc de trong!\n");
            continue;
        }
        if (tripIDExisted(newTrip.tripID)) {
            printf("Ma chuyen xe da ton tai!\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Nhap ten diem di: ");
        cleanInput(newTrip.departure.name, sizeof(newTrip.departure.name));
        if (strlen(newTrip.departure.name) == 0) {
            printf("Ten diem di khong duoc de trong!\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Nhap dia chi diem di: ");
        cleanInput(newTrip.departure.address, sizeof(newTrip.departure.address));
        if (strlen(newTrip.departure.address) == 0) {
            printf("Dia chi diem di khong duoc de trong!\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Nhap ten diem den: ");
        cleanInput(newTrip.destination.name, sizeof(newTrip.destination.name));
        if (strlen(newTrip.destination.name) == 0) {
            printf("Ten diem den khong duoc de trong!\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Nhap dia chi diem den: ");
        cleanInput(newTrip.destination.address, sizeof(newTrip.destination.address));
        if (strlen(newTrip.destination.address) == 0) {
            printf("Dia chi diem den khong duoc de trong!\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Nhap ngay di (ngay thang nam):\n");
        printf("Ngay: ");
        char date[16];
        cleanInput(date, sizeof(date));
        newTrip.h.day = atoi(date);
        printf("Thang: ");
        cleanInput(date, sizeof(date));
        newTrip.h.month = atoi(date);
        printf("Nam: ");
        cleanInput(date, sizeof(date));
        newTrip.h.year = atoi(date);
        if (!validateDay(newTrip.h.day, newTrip.h.month, newTrip.h.year)) {
            printf("Ngay khong hop le. Nhap lai.\n");
            continue;
        }
        break;
    }

    newTrip.totalSeats = inputSeats("Nhap tong so ghe:");
    newTrip.bookedSeats = 0;
    newTrip.status = 1;

    listTrips[n_trips++] = newTrip;

    printf("\nThem chuyen xe thanh cong: %s (%s -> %s) Ngay %02d/%02d/%04d, Ghe: %d\n",newTrip.tripID, newTrip.departure.name, newTrip.destination.name,newTrip.h.day, newTrip.h.month, newTrip.h.year, newTrip.totalSeats);
    getchar();
}

void listTrip() {
	//danh sach chuyen di
	int noBack=1; 
	fflush(stdin);
	char answer;
	int start,end;
	int totalPages=n_trips/itemsPerPage+((n_trips%itemsPerPage==0)?0:1);
	if(n_trips==0){
		printf("\nChua co chuyen xe nao trong he thong!");
	}
	while(noBack){
		printf("\nTong so trang :%d,thong tin chuyen di trang thu :%d\n",totalPages,page);
		for(int i=1;i<80;i++){
    		printf("-");
		}
		printf("\n| %-8s | %-18s -> %-18s | %-10s | %-8s |\n", "ID", "DIEM DI", "DIEM DEN", "NGAY", "GHE(D/T)");
		for(int i=1;i<80;i++){
    		printf("-");
		}
		for(int i=(page-1)*itemsPerPage;i<page*itemsPerPage;i++){
			Trip t =listTrips[i];
			if(i<n_trips){
				printf("\n| %-8s | %-18s -> %-18s | %02d/%02d/%04d | %3d/%-3d  |\n",t.tripID,t.departure.name,t.destination.name,t.h.day, t.h.month, t.h.year,t.bookedSeats, t.totalSeats);
				for(int i=1;i<80;i++){
    				printf("-");
				}
			}
		}	
		int continueDisplay=1;
		while(continueDisplay){
			printf("\nBan muon hien thi tiep khong (y/n)?");
			answer=getchar();
			switch(answer){
				case 'y':{
					do{
						printf("\nNhap so trang hien thi :");
						scanf("%d",&page);
						if(page<1||page>totalPages){
							printf("\nBan chi duoc nhap so trang tu 1 den %d",totalPages);
						}
					}while(page<1||page>totalPages);
					fflush(stdin);
					continueDisplay=0;
					break;
				}
				case 'n':{
					noBack=0;
					continueDisplay=0;
					break;
				}
				default:
					printf("\nBan chon khong dung!!!");
			}
		}
	}
}

void updateTrip() {
	//cap nhat chuyen di
    if (n_trips == 0) {
        printf("\nChua co chuyen xe nao de cap nhat!\n");
        getchar();
        return;
    }

    char tripID[20];
    printf("\nNhap ma chuyen xe muon cap nhat: ");
    cleanInput(tripID, sizeof(tripID));

    int index = findTripIndex(tripID);
    if (index == -1) {
        printf("\nKhong tim thay chuyen xe!\n");
        getchar();
        return;
    }

    Trip *t = &listTrips[index];
    char input[200];

    printf("\n======= CAP NHAT CHO CHUYEN XE %s =======\n", t->tripID);
    printf("Nhap ten diem di moi: ", t->departure.name);
    cleanInput(input, sizeof(input));
    if (strlen(input) > 0){
    	strncpy(t->departure.name, input, sizeof(t->departure.name)-1);
	}
    printf("Nhap dia chi diem di moi: ", t->departure.address);
    cleanInput(input, sizeof(input));
    if (strlen(input) > 0){
    	strncpy(t->departure.address, input, sizeof(t->departure.address)-1);
	}
    printf("Nhap ten diem den moi: ", t->destination.name);
    cleanInput(input, sizeof(input));
    if (strlen(input) > 0){
    	strncpy(t->destination.name, input, sizeof(t->destination.name)-1);
	}
    printf("Nhap dia chi diem den moi: ", t->destination.address);
    cleanInput(input, sizeof(input));
    if (strlen(input) > 0){
    	strncpy(t->destination.address, input, sizeof(t->destination.address)-1);
	}
    printf("Nhap ngay di moi (hien tai %02d/%02d/%04d):\n", t->h.day, t->h.month, t->h.year);
    printf("Ngay: ");
    cleanInput(input, sizeof(input));
    int d = atoi(input);
    printf("Thang: ");
    cleanInput(input, sizeof(input));
    int m = atoi(input);
    printf("Nam: ");
    cleanInput(input, sizeof(input));
    int y = atoi(input);
    if (d != 0 || m != 0 || y != 0) {
        if (validateDay(d, m, y)) {
            t->h.day = d; 
			t->h.month = m; 
			t->h.year = y;
        } else {
            printf("Ngay moi khong hop le.\n");
        }
    }
    printf("Nhap tong so ghe moi (hien tai da dat %d): ", t->bookedSeats);
    int total = inputSeats("Nhap so :");
    if (total != 0) {
        if (total < t->bookedSeats) {
            printf("Tong so ghe moi khong the nho hon so ghe da dat (%d).\n", t->bookedSeats);
        } else {
            t->totalSeats = total;
        }
    }

    printf("Cap nhat chuyen xe %s thanh cong.\n", t->tripID);
    getchar();
}
void bookTickets() {
	//dat ve 
    if (n_trips == 0) {
        printf("\nChua co chuyen xe nao!\n");
        getchar();
        return;
    }

    char tripID[20];
    printf("\nNhap ma chuyen xe muon dat ve: ");
    cleanInput(tripID, sizeof(tripID));
    int index = findTripIndex(tripID);
    if (index == -1) {
        printf("Khong tim thay chuyen xe!\n");
        getchar();
        return;
    }

    Trip *t = &listTrips[index];

    printf("\n========== THONG TIN CHUYEN XE ==========\n");
    printf("Ma chuyen: %s\n", t->tripID);
    printf("Tuyen: %s -> %s\n", t->departure.name, t->destination.name);
    printf("Ngay: %02d/%02d/%04d\n", t->h.day, t->h.month, t->h.year);
    printf("Ghe: %d / %d (Da dat / Tong)\n", t->bookedSeats, t->totalSeats);

    if (t->bookedSeats >= t->totalSeats) {
        printf("Het ghe!\n");
        getchar();
        return;
    }
    int seat;
    while (1) {
        printf("Nhap so ghe muon dat (1-%d): ", t->totalSeats);
        char buf[32];
        cleanInput(buf, sizeof(buf));
        seat = atoi(buf);
        if (seat < 1 || seat > t->totalSeats) {
            printf("So ghe khong hop le. Nhap lai.\n");
            continue;
        }
        if (seatBooked(t->tripID, seat)) {
            printf("Ghe %d da duoc dat. Chon ghe khac.\n", seat);
            continue;
        }
        break;
    }

    Passenger p;
    while (1) {
        printf("Nhap ten hanh khach: ");
        cleanInput(p.name, sizeof(p.name));
        if (strlen(p.name) == 0) {
            printf("Ten khong duoc de trong.\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Nhap SDT hanh khach: ");
        cleanInput(p.phone, sizeof(p.phone));
        if (!isValidPhone(p.phone)) {
            printf("SDT khong hop le (9-12 chu so). Nhap lai.\n");
            continue;
        }
        break;
    }

    int price;
    while (1) {
        printf("Nhap gia ve (VND): ");
        char VND[32];
        cleanInput(VND, sizeof(VND));
        price = atoi(VND);
        if (price <= 0) {
            printf("Gia ve phai > 0. Nhap lai.\n");
            continue;
        }
        break;
    }
    Ticket tk;
    generateTicketID(tk.ticketID);
    strcpy(tk.tripID, t->tripID);
    tk.seatNumber = seat;
    tk.price = price;
    tk.paymentStatus = 0;
    tk.bookingDate = getToday();
    strncpy(tk.passenger.name, p.name, sizeof(tk.passenger.name)-1);
    strncpy(tk.passenger.phone, p.phone, sizeof(tk.passenger.phone)-1);

    if (n_tickets < MAX_TICKET) {
        listTickets[n_tickets++] = tk;
        t->bookedSeats++;
        printf("\n========= DAT VE THANH CONG =========\n");
        printf("Ma ve: %s\n", tk.ticketID);
        printf("Chuyen: %s\n", tk.tripID);
        printf("Hanh khach: %s\n", tk.passenger.name);
        printf("SDT: %s\n", tk.passenger.phone);
        printf("Ghe: %d\n", tk.seatNumber);
        printf("Gia: %d VND\n", tk.price);
        printf("Ngay dat: %02d/%02d/%04d\n", tk.bookingDate.day, tk.bookingDate.month, tk.bookingDate.year);
    } else {
        printf("Vuot so luong ticket luu tru!\n");
    }
    getchar();
}
void menuManagement() {
	//danh sach chuong trinh
	Trip t1;
	strcpy(t1.tripID,"DP01");
	strcpy(t1.departure.name,"Ha Noi");
	strcpy(t1.departure.address,"Ha Dong");
	strcpy(t1.destination.name,"Vinh Phuc");
	strcpy(t1.destination.address,"Yen Lac");
	t1.h.day=28;
	t1.h.month= 12;
	t1.h.year=2025;
	t1.totalSeats=50;
	t1.bookedSeats=0;
	listTrips[0]=t1;
	
	
	Trip t2;
	strcpy(t2.tripID,"DP02");
	strcpy(t2.departure.name,"Ha Noi");
	strcpy(t2.departure.address,"Noi Bai");
	strcpy(t2.destination.name,"Ho Chi Minh");
	strcpy(t2.destination.address,"Tan Son Nhat");
	t2.h.day=28;
	t2.h.month= 12;
	t2.h.year=2025;
	t2.totalSeats=50;
	t2.bookedSeats=0;
	listTrips[1]=t2;
	
	Trip t3;
	strcpy(t3.tripID,"DP03");
	strcpy(t3.departure.name,"Hai Phong");
	strcpy(t3.departure.address,"Hai Phong");
	strcpy(t3.destination.name,"Ho Chi Minh");
	strcpy(t3.destination.address,"Tan Son Nhat");
	t3.h.day=28;
	t3.h.month= 12;
	t3.h.year=2025;
	t3.totalSeats=50;
	t3.bookedSeats=0;
	listTrips[2]=t3;
	
	Trip t4;
	strcpy(t4.tripID,"DP04");
	strcpy(t4.departure.name,"Vinh Phuc");
	strcpy(t4.departure.address,"Vinh Yen");
	strcpy(t4.destination.name,"Ha Long");
	strcpy(t4.destination.address,"Ha Long");
	t4.h.day=28;
	t4.h.month= 12;
	t4.h.year=2025;
	t4.totalSeats=50;
	t4.bookedSeats=0;
	listTrips[3]=t4;
	
	Trip t5;
	strcpy(t5.tripID,"DP05");
	strcpy(t5.departure.name,"Vinh Phuc");
	strcpy(t5.departure.address,"Yen Lac");
	strcpy(t5.destination.name,"Ha Giang");
	strcpy(t5.destination.address,"Dong Van");
	t5.h.day=28;
	t5.h.month= 12;
	t5.h.year=2025;
	t5.totalSeats=50;
	t5.bookedSeats=0;
	listTrips[4]=t5;
	
	Trip t6;
	strcpy(t6.tripID,"DP06");
	strcpy(t6.departure.name,"Da Nang");
	strcpy(t6.departure.address,"Da Nang");
	strcpy(t6.destination.name,"Ha Noi");
	strcpy(t6.destination.address,"Ha Dong");
	t6.h.day=28;
	t6.h.month= 12;
	t6.h.year=2025;
	t6.totalSeats=50;
	t6.bookedSeats=0;
	listTrips[5]=t6;
	
	Trip t7;
	strcpy(t7.tripID,"DP07");
	strcpy(t7.departure.name,"Ha Noi");
	strcpy(t7.departure.address,"Ha Dong");
	strcpy(t7.destination.name,"Da Nang");
	strcpy(t7.destination.address,"Da Nang");
	t7.h.day=28;
	t7.h.month= 12;
	t7.h.year=2025;
	t7.totalSeats=50;
	t7.bookedSeats=0;
	listTrips[6]=t7;
	
	Trip t8;
	strcpy(t8.tripID,"DP08");
	strcpy(t8.departure.name,"Ho Chi Minh");
	strcpy(t8.departure.address,"Ben Thanh");
	strcpy(t8.destination.name,"Ha Noi");
	strcpy(t8.destination.address,"Ha Dong");
	t8.h.day=28;
	t8.h.month= 12;
	t8.h.year=2025;
	t8.totalSeats=50;
	t8.bookedSeats=0;
	listTrips[7]=t8;
	
	n_trips=8;
    int choice;
    
    while (1) {
        system("cls");
        printf("============================================================\n");
        printf("|                     QUAN LY VE XE KHACH                  |\n");
        printf("============================================================\n");
        printf("|1. Them chuyen xe moi                                     |\n");
        printf("|2. Cap nhat thong tin chuyen xe                           |\n");
        printf("|3. Dat ve                                                 |\n");
        printf("|4. Kiem tra tinh trang ve                                 |\n");
        printf("|5. Liet ke chuyen xe                                      |\n");
        printf("|6. Thanh toan ve                                          |\n");
        printf("|7. Quan ly trang thai ve                                  |\n");
        printf("|8. Bao cao doanh thu                                      |\n");
        printf("|9. Thoat                                                  |\n");
        printf("============================================================\n");
        printf("Chon: ");
        scanf("%d",&choice);
        getchar();
        switch (choice) {
            case 1: {
            	system("cls"); 
				addTrip();
				break;
			}
            case 2:{
            	system("cls");
				updateTrip();
				break;
			}
            case 3:{
            	system("cls");
				bookTickets();
				break;
			}
            case 4:{
            	system("cls");
            	ticketStatus();
				break;
			}
            case 5:{
            	system("cls");
				displayTrips();
				break;
			}
            case 6: {
            	system("cls");
            	payTickets();
				break;
			}
            case 7:{
            	system("cls");
            	lockTickets();
				break;
			}
            case 8:{
            	system("cls");
            	reportRevenueAndStatistics(listTickets, n_tickets, listTrips, n_trips);
				break;
			}
            case 9:
            	printf("\nCam on vi da den.");
            	getchar();
            	break;
            default: 
				printf("Lua chon khong hop le.\n");
				getchar();
        }
    }
}
void ticketStatus(){
	//kiem tra tinh trang ve
	if(n_tickets==0){
		printf("\nChua co ve nao trong he thong!\n");
		getchar();
		return;
	}
	char id[20];
	printf("\nNhap ma ve :");
	cleanInput(id,sizeof(id));
	if(strlen(id)==0){
		printf("\nMa ve khong duoc de trong!");
		getchar();
		return;
	}
	int index=findTicketID(id);
	if(index==-1){
		printf("\nKhong tim thay ve!\n");
		getchar();
		return;
	}
	Ticket *t=&listTickets[index];
	printf("================THONG TIN VE================");
	printf("\nMa ve :%s",t->ticketID);
	printf("\nMa chuyen xe:%s",t->tripID);
	printf("\nTen hanh khach:%s",t->passenger.name);
	printf("\nSo dien thoai:%s",t->passenger.phone);
	printf("\nSo ghe:%d",t->seatNumber);
	printf("\nNgay dat ve :%2d/%2d/%4d",t->bookingDate.day,t->bookingDate.month,t->bookingDate.year);
	printf("\nTrang thai thanh toan:%s",t->paymentStatus==1? "Da thanh toan":"Chua thanh toan");
	getchar();
}
int displayTrips(){
	listTrip();
	return 0;
}
void payTickets(){
	
	char ticketID[20];
	if(n_tickets==0){
		printf("\nKhong co ve .Chua the thanh toan");
		getchar();
		return;
	}
	printf("\nNhap ma ve muon thanh toan:");
	cleanInput(ticketID,sizeof(ticketID));
	if(strlen(ticketID)==0){
		printf("\nMa ve khong duoc de trong!");
		getchar();
		return;
	}
	int find =-1;
	for(int i=0;i<n_tickets;i++){
		if(strcmp(listTickets[i].ticketID,ticketID)==0){
			find = i;
			break;
		}
	}
	if(find==-1){
		printf("\nKhong tim thay ve co ma %s\n",ticketID);
		getchar();
		return;
	}
	Ticket *t=&listTickets[find];
	
	if(t->isLocked==1){
		printf("\nVe cua ban khong the thanh toan\n");
		getchar();
		return;
	}
	if(t->paymentStatus==1){
		printf("\nVe cua ban da thanh toan ");
		getchar();
		return;
	}
	t->paymentStatus=1;
	printf("\nThanh toan thanh cong ve %s",t->ticketID);
	getchar();
	return;
}
void lockTickets(){
	//khoa,huy ve
	if(n_tickets==0){
		printf("\nNhap ID ve ban muon huy/khoa:");
		getchar();
		return;
	}
	char ticketID[20];
	printf("\nNhap ID ve ban muon huy/khoa:");
	cleanInput(ticketID,sizeof(ticketID));
	if(strlen(ticketID)==0){
		printf("\nID ve khong duoc de trong!");
		getchar();
		return;
	}
	int find=-1;
	for(int i=0;i<n_tickets;i++){
		if(strcmp(listTickets[i].ticketID,ticketID)==0){
			find=i;
			break;
		}
	}
	if(find ==-1){
		printf("\nKhong tim thay ve");
		getchar();
		return;
	}
	Ticket *t=&listTickets[find];
	if(t->isCanceled){
		printf("\nVe da bi huy truoc do!");
		getchar();
		return;
	}
	if(t->isLocked){
		printf("\nVe da bi khoa truoc do");
		getchar();
		return;
	}
	printf("\n1.Khoa ve");
	printf("\n2.Huy ve");
	printf("\n3.Thoat");
	printf("\nLua chon:");
	int choice;
	scanf("%d",&choice);
	getchar();
	switch(choice){
		case 1:{
			if(t->isLocked){
				printf("\nVe da bi khoa truoc do");
				getchar();
				return;
			}
			t->isLocked=1;
			printf("\nnVe da khoa thanh cong");
			getchar();
			break;
		}
		case 2:{
			if(t->paymentStatus==1){
				printf("\nKhong the huy:Ve da duoc thanh toan truoc do!");
				getchar();
				return;
			}
			if(t->isCanceled){
				printf("\nVe da bi huy truoc do ");
				getchar();
				return;
			}
			t->isCanceled=1;
			int tripIndex = findTripIndex(t->tripID);
			if(tripIndex!=-1){
				if(listTrips[tripIndex].bookedSeats>0){
					listTrips[tripIndex].bookedSeats--;
				}
			}
			printf("\nVe da duoc huy thanh cong");
			getchar();
			break;
		}
		case 3:{
			break;
		}
		default:
			printf("\nLoi-Lua chon cua ban khong hop le!");
			getchar();
	}
}

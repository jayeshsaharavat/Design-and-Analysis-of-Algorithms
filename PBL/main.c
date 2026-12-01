#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

/* SMART PARKING PROJECT - STANDARD C11
   Algorithms: Merge Sort, Binary Search, Greedy, Dijkstra,
   KMP, 0/1 Knapsack, Bipartite Matching.
   Each algorithm is explained beside its implementation. */

#define MAX_SLOTS 1200
#define MAX_ZONES 6
#define INF 100000000
#define MAX_REQUESTS 20

typedef struct {
    int id, zone, distance, price, occupied;
    char type[12];                 /* CAR, BIKE or EV */
    char vehicle[24];              /* empty when not reserved */
} Slot;

Slot slots[MAX_SLOTS];
int count = 0;
int roads[MAX_ZONES][MAX_ZONES];

/* Read an integer safely, rejecting text and malformed inputs. */
int readInt(const char *prompt) {
    char line[128], extra;
    int x;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(line, sizeof line, stdin)) exit(0);
        if (sscanf(line, " %d %c", &x, &extra) == 1) return x;
        puts("Please enter a valid whole number.");
    }
}

/* A small road network: vertex 0 is the entrance, 1..5 are zones. */
void setupRoads(void) {
    int edges[][3] = {{0,1,4},{0,2,7},{1,2,2},{1,3,6},
                      {2,3,3},{2,4,5},{3,4,2},{3,5,6},{4,5,3}};
    int i, j;
    for (i=0;i<MAX_ZONES;i++)
        for (j=0;j<MAX_ZONES;j++)
            roads[i][j] = (i==j) ? 0 : INF;
    for (i=0;i<(int)(sizeof edges/sizeof edges[0]);i++) {
        int a=edges[i][0], b=edges[i][1], w=edges[i][2];
        roads[a][b]=roads[b][a]=w;
    }
}

/* Dijkstra: shortest routes from the entrance on nonnegative roads.
   This simple adjacency-matrix version takes O(V^2) time. */
void dijkstra(int dist[], int parent[]) {
    int used[MAX_ZONES]={0}, i, j, step;
    for (i=0;i<MAX_ZONES;i++) { dist[i]=INF; parent[i]=-1; }
    dist[0]=0;
    for (step=0;step<MAX_ZONES;step++) {
        int u=-1;
        for (i=0;i<MAX_ZONES;i++)
            if (!used[i] && (u==-1 || dist[i]<dist[u])) u=i;
        if (u==-1 || dist[u]==INF) break;
        used[u]=1;
        for (j=0;j<MAX_ZONES;j++)
            if (!used[j] && roads[u][j]<INF &&
                dist[u]+roads[u][j]<dist[j]) {
                dist[j]=dist[u]+roads[u][j];
                parent[j]=u;
            }
    }
}

void showRoute(int zone) {
    int dist[MAX_ZONES], parent[MAX_ZONES], path[MAX_ZONES], n=0, v, i;
    if (zone<1 || zone>=MAX_ZONES) { puts("Invalid zone."); return; }
    dijkstra(dist,parent);
    if (dist[zone]==INF) { puts("Zone is unreachable."); return; }
    for (v=zone;v!=-1;v=parent[v]) path[n++]=v;
    printf("Shortest route: ");
    for (i=n-1;i>=0;i--) printf("%s%d", i==n-1?"":" -> ",path[i]);
    printf(" | Road distance: %d units\n",dist[zone]);
}

/* CSV storage keeps reservations between program runs. */
void saveData(void) {
    FILE *f=fopen("parking_slots.csv","w");
    int i;
    if (!f) { perror("Could not save parking_slots.csv"); return; }
    fprintf(f,"id,zone,distance,price,occupied,type,vehicle\n");
    for (i=0;i<count;i++)
        fprintf(f,"%d,%d,%d,%d,%d,%s,%s\n",slots[i].id,slots[i].zone,
                slots[i].distance,slots[i].price,slots[i].occupied,
                slots[i].type,slots[i].vehicle);
    fclose(f);
}

void generateSample(void) {
    int i;
    count=550;
    for (i=0;i<count;i++) {
        slots[i].id=1001+i;
        slots[i].zone=1+(i%5);
        slots[i].distance=50+(i*37)%900;
        slots[i].price=20+(i*13)%100;
        slots[i].occupied=(i%7==0);
        strcpy(slots[i].type, i%10==0?"EV":(i%4==0?"BIKE":"CAR"));
        if (slots[i].occupied) snprintf(slots[i].vehicle,24,"SAMPLE%04d",i);
        else slots[i].vehicle[0]='\0';
    }
    saveData();
}

void loadData(void) {
    FILE *f=fopen("parking_slots.csv","r");
    char line[256], type[12], vehicle[24];
    if (!f) { generateSample(); return; }
    fgets(line,sizeof line,f); /* skip CSV header */
    count=0;
    while (count<MAX_SLOTS && fgets(line,sizeof line,f)) {
        Slot s;
        int fields=sscanf(line,"%d,%d,%d,%d,%d,%11[^,],%23[^\r\n]",
            &s.id,&s.zone,&s.distance,&s.price,&s.occupied,type,vehicle);
        if (fields==7 && s.zone>=1 && s.zone<MAX_ZONES &&
            s.distance>=0 && s.price>=0 && (s.occupied==0 || s.occupied==1)) {
            strcpy(s.type,type);
            strcpy(s.vehicle,vehicle);
            if (strcmp(s.vehicle,"-")==0) s.vehicle[0]='\0';
            slots[count++]=s;
        } else if (fields==6 && s.zone>=1 && s.zone<MAX_ZONES &&
                   s.distance>=0 && s.price>=0 && (s.occupied==0 || s.occupied==1)) {
            strcpy(s.type,type); s.vehicle[0]='\0'; slots[count++]=s;
        }
    }
    fclose(f);
    if (!count) generateSample();
}

void displaySlots(void) {
    int i, limit=readInt("How many slots to show (0 for all)? ");
    if (limit<0) { puts("Invalid number."); return; }
    if (limit==0 || limit>count) limit=count;
    printf("\n%-7s %-6s %-9s %-7s %-9s %-7s %s\n",
           "ID","Zone","Distance","Price","Status","Type","Vehicle");
    for (i=0;i<limit;i++)
        printf("%-7d %-6d %-9d %-7d %-9s %-7s %s\n",
            slots[i].id,slots[i].zone,slots[i].distance,slots[i].price,
            slots[i].occupied?"Booked":"Free",slots[i].type,
            slots[i].occupied?slots[i].vehicle:"-");
}

/* Merge Sort: stable O(n log n) sorting with O(n) extra memory.
   Sort a COPY for display, keeping the original records unchanged. */
int before(const Slot *a, const Slot *b, int byPrice) {
    int x=byPrice?a->price:a->distance;
    int y=byPrice?b->price:b->distance;
    return x<y || (x==y && a->id<=b->id);
}
void mergeSort(Slot a[], Slot temp[], int left, int right, int byPrice) {
    int mid, i, j, k;
    if (left>=right) return;
    mid=left+(right-left)/2;
    mergeSort(a,temp,left,mid,byPrice);
    mergeSort(a,temp,mid+1,right,byPrice);
    i=left; j=mid+1; k=left;
    while (i<=mid && j<=right)
        temp[k++]=before(&a[i],&a[j],byPrice)?a[i++]:a[j++];
    while (i<=mid) temp[k++]=a[i++];
    while (j<=right) temp[k++]=a[j++];
    for (k=left;k<=right;k++) a[k]=temp[k];
}
void sortDisplay(void) {
    Slot *copy, *temp;
    int i, byPrice=readInt("Sort by 1=Distance or 2=Price: ");
    if (byPrice!=1 && byPrice!=2) { puts("Invalid option."); return; }
    copy=malloc((size_t)count*sizeof *copy);
    temp=malloc((size_t)count*sizeof *temp);
    if (!copy || !temp) { puts("Not enough memory."); free(copy);free(temp);return; }
    memcpy(copy,slots,(size_t)count*sizeof *copy);
    mergeSort(copy,temp,0,count-1,byPrice==2);
    printf("\nFirst 20 sorted slots (ID, distance, price):\n");
    for (i=0;i<count && i<20;i++)
        printf("%d  %d  %d\n",copy[i].id,copy[i].distance,copy[i].price);
    free(copy); free(temp);
}

/* Binary Search: O(log n), requires ascending slot IDs.
   Sample CSV is in ID order; loaded files are validated by this function. */
int binarySearch(int id) {
    int low=0, high=count-1;
    while (low<=high) {
        int mid=low+(high-low)/2;
        if (slots[mid].id==id) return mid;
        if (slots[mid].id<id) low=mid+1;
        else high=mid-1;
    }
    return -1;
}
int linearSearch(int id) {
    int i;
    for (i=0;i<count;i++) if (slots[i].id==id) return i;
    return -1;
}
void ensureIdOrder(void) {
    int i,j;
    /* Insertion sort only on load for ID index; not used in performance demo. */
    for (i=1;i<count;i++) {
        Slot key=slots[i];
        j=i-1;
        while (j>=0 && slots[j].id>key.id) {slots[j+1]=slots[j];j--;}
        slots[j+1]=key;
    }
}
void findSlot(void) {
    int id=readInt("Enter slot ID: "), i=binarySearch(id);
    if (i<0) { puts("Slot not found."); return; }
    printf("Slot %d | Zone %d | Distance %d | Price %d | %s | %s\n",
           slots[i].id,slots[i].zone,slots[i].distance,slots[i].price,
           slots[i].type,slots[i].occupied?"Booked":"Free");
}

int validType(const char *type) {
    return !strcmp(type,"CAR") || !strcmp(type,"BIKE") || !strcmp(type,"EV");
}
void readType(char type[]) {
    char line[80];
    printf("Vehicle type (CAR/BIKE/EV): ");
    if (!fgets(line,sizeof line,stdin)) exit(0);
    if (sscanf(line,"%11s",type)!=1) type[0]='\0';
}
void readVehicle(char vehicle[]) {
    char line[80];
    printf("Vehicle registration (no spaces/commas): ");
    if (!fgets(line,sizeof line,stdin)) exit(0);
    if (sscanf(line,"%23s",vehicle)!=1) vehicle[0]='\0';
}
int vehicleExists(const char *vehicle) {
    int i;
    for (i=0;i<count;i++)
        if (slots[i].occupied && !strcmp(slots[i].vehicle,vehicle)) return 1;
    return 0;
}

/* Greedy: choose the minimum score among compatible, FREE slots.
   This is optimal for ONE immediate request under the given score,
   but not necessarily optimal for a batch of competing requests. O(n). */
int bestSlot(const char *type, int mode) {
    int i,best=-1,dist[MAX_ZONES],parent[MAX_ZONES];
    dijkstra(dist,parent);
    for (i=0;i<count;i++) {
        int score, bestScore;
        if (slots[i].occupied || strcmp(slots[i].type,type)) continue;
        score=(mode==1)?slots[i].price:(slots[i].distance+dist[slots[i].zone]);
        if (best==-1) {best=i;continue;}
        bestScore=(mode==1)?slots[best].price:
            (slots[best].distance+dist[slots[best].zone]);
        if (score<bestScore || (score==bestScore && slots[i].id<slots[best].id)) best=i;
    }
    return best;
}
void reserveSlot(void) {
    char type[12],vehicle[24];
    int mode,i;
    readType(type);
    if (!validType(type)) {puts("Invalid vehicle type.");return;}
    mode=readInt("Priority: 1=Cheapest, 2=Nearest: ");
    if (mode!=1 && mode!=2) {puts("Invalid priority.");return;}
    i=bestSlot(type,mode);
    if (i<0) {puts("No compatible free slots.");return;}
    printf("Suggested slot %d (Zone %d, Price %d, Distance %d)\n",
           slots[i].id,slots[i].zone,slots[i].price,slots[i].distance);
    readVehicle(vehicle);
    if (!vehicle[0] || strchr(vehicle,',') || vehicleExists(vehicle)) {
        puts("Invalid or already booked vehicle registration.");return;
    }
    slots[i].occupied=1;
    strcpy(slots[i].vehicle,vehicle);
    saveData();
    printf("Reservation successful: %s -> Slot %d\n",vehicle,slots[i].id);
    showRoute(slots[i].zone);
}
void cancelReservation(void) {
    int id=readInt("Enter reserved slot ID: "),i=binarySearch(id);
    if (i<0 || !slots[i].occupied) {puts("No reservation for this slot.");return;}
    slots[i].occupied=0; slots[i].vehicle[0]='\0';
    saveData(); puts("Reservation cancelled.");
}

/* KMP: O(text length + pattern length) substring search.
   Here it searches the vehicle registration field of each booking. */
void makeLPS(const char *pat,int lps[],int m) {
    int i=1,len=0;
    lps[0]=0;
    while (i<m) {
        if (pat[i]==pat[len]) lps[i++]=++len;
        else if (len) len=lps[len-1];
        else lps[i++]=0;
    }
}
int kmpContains(const char *text,const char *pat) {
    int m=(int)strlen(pat),n=(int)strlen(text),i=0,j=0,lps[24];
    if (!m) return 1;
    if (m>23) return 0;
    makeLPS(pat,lps,m);
    while (i<n) {
        if (text[i]==pat[j]) {i++;j++;if (j==m) return 1;}
        else if (j) j=lps[j-1];
        else i++;
    }
    return 0;
}
void searchVehicles(void) {
    char pattern[24];
    int i,found=0;
    readVehicle(pattern);
    if (!pattern[0]) {puts("Empty pattern.");return;}
    for (i=0;i<count;i++)
        if (slots[i].occupied && kmpContains(slots[i].vehicle,pattern)) {
            printf("Vehicle %-23s Slot %d\n",slots[i].vehicle,slots[i].id);
            found++;
        }
    printf("Matches: %d\n",found);
}

/* 0/1 Knapsack DP: maximize value within an integer budget.
   O(n*budget) time and O(budget) extra memory.
   Illustrative requests: each item can be selected only once. */
void knapsackDemo(void) {
    int weight[]={2,3,4,5,6}, value[]={40,50,65,80,90};
    int budget=readInt("Resource budget (1 to 100): ");
    int dp[101]={0},i,w;
    if (budget<1 || budget>100) {puts("Invalid budget.");return;}
    for (i=0;i<5;i++)
        for (w=budget;w>=weight[i];w--)
            if (dp[w-weight[i]]+value[i]>dp[w])
                dp[w]=dp[w-weight[i]]+value[i];
    printf("Maximum value with budget %d = %d\n",budget,dp[budget]);
}

/* Bipartite Matching: maximum number of compatible requests assigned
   to distinct free slots. DFS augmenting paths, O(R*S*R) upper bound
   for this simple adjacency-list-free demonstration. */
int matchSlot[MAX_SLOTS],seen[MAX_SLOTS];
char requestTypes[MAX_REQUESTS][12];
int matchDFS(int request) {
    int s;
    for (s=0;s<count;s++) {
        if (slots[s].occupied || strcmp(slots[s].type,requestTypes[request]) || seen[s]) continue;
        seen[s]=1;
        if (matchSlot[s]==-1 || matchDFS(matchSlot[s])) {
            matchSlot[s]=request;return 1;
        }
    }
    return 0;
}
void matchingDemo(void) {
    int n=readInt("Number of incoming vehicles (1 to 20): "),i,s,total=0;
    if (n<1 || n>MAX_REQUESTS) {puts("Invalid number.");return;}
    for (i=0;i<n;i++) {
        printf("Request %d: ",i+1);
        readType(requestTypes[i]);
        if (!validType(requestTypes[i])) {puts("Invalid type; demonstration cancelled.");return;}
    }
    for (s=0;s<count;s++) matchSlot[s]=-1;
    for (i=0;i<n;i++) {
        memset(seen,0,sizeof seen);
        if (matchDFS(i)) total++;
    }
    printf("Maximum compatible assignments: %d of %d\n",total,n);
    for (s=0;s<count;s++)
        if (matchSlot[s]!=-1)
            printf("Request %d (%s) -> Slot %d\n",matchSlot[s]+1,
                   requestTypes[matchSlot[s]],slots[s].id);
    puts("Demonstration only: reservations are not modified.");
}

/* Benchmark: linear search vs binary search, using repeated lookups
   so the clock can measure a meaningful interval. */
void benchmark(void) {
    const int repeats=100000;
    volatile int checksum=0;
    int i, id;
    clock_t start;
    double linear,binary;
    start=clock();
    for (i=0;i<repeats;i++) {
        id=1001+(i%count);
        checksum+=linearSearch(id);
    }
    linear=(double)(clock()-start)/CLOCKS_PER_SEC;
    start=clock();
    for (i=0;i<repeats;i++) {
        id=1001+(i%count);
        checksum+=binarySearch(id);
    }
    binary=(double)(clock()-start)/CLOCKS_PER_SEC;
    printf("\n%d repeated searches over %d slots:\n",repeats,count);
    printf("Linear Search: %.6f seconds\n",linear);
    printf("Binary Search: %.6f seconds\n",binary);
    printf("Checksum (prevents optimization): %d\n",(int)checksum);
    puts("Times vary by compiler, CPU and dataset.");
}
void statistics(void) {
    int i,freeCount=0,booked=0;
    for (i=0;i<count;i++) {
        if (slots[i].occupied) booked++;
        else freeCount++;
    }
    printf("Total: %d | Available: %d | Booked: %d\n",count,freeCount,booked);
}
int main(void) {
    int choice,zone;
    setupRoads(); loadData(); ensureIdOrder();
    puts("SMART PARKING ALLOCATION AND RESERVATION PLATFORM (C)");
    printf("Loaded %d parking slots.\n",count);
    for (;;) {
        puts("\n1. Display slots\n2. Find slot by ID (Binary Search)");
        puts("3. Sort slots (Merge Sort)\n4. Reserve best slot (Greedy)");
        puts("5. Cancel reservation\n6. Shortest route (Dijkstra)");
        puts("7. Search vehicle pattern (KMP)\n8. Parking statistics");
        puts("9. Knapsack demo\n10. Bipartite Matching demo");
        puts("11. Search benchmark\n0. Exit");
        choice=readInt("Choose: ");
        switch (choice) {
            case 1: displaySlots();break;
            case 2: findSlot();break;
            case 3: sortDisplay();break;
            case 4: reserveSlot();break;
            case 5: cancelReservation();break;
            case 6: zone=readInt("Destination zone (1-5): ");showRoute(zone);break;
            case 7: searchVehicles();break;
            case 8: statistics();break;
            case 9: knapsackDemo();break;
            case 10: matchingDemo();break;
            case 11: benchmark();break;
            case 0: puts("Goodbye!");return 0;
            default: puts("Invalid menu option.");
        }
    }
}

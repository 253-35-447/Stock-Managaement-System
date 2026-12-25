#include "common.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
Product products[MAX_PRODUCTS]; int productCount=0;
Account owners[MAX_USERS],customers[MAX_USERS]; int ownerCount=0,customerCount=0;
Sale sales[MAX_SALES]; int saleCount=0; EMI emis[MAX_EMI]; int emiCount=0;
static const char *shops[]={"Grocery","IT & Electronics","Medical","Clothing","Stationery"};
int readInt(const char *p){char b[100],*e;long v;for(;;){printf("%s",p);if(!fgets(b,sizeof b,stdin))return 0;v=strtol(b,&e,10);if(e!=b&&(*e=='\n'||*e=='\0'))return (int)v;puts("Enter a valid number.");}}
double readDouble(const char *p){char b[100],*e;double v;for(;;){printf("%s",p);if(!fgets(b,sizeof b,stdin))return 0;v=strtod(b,&e);if(e!=b&&(*e=='\n'||*e=='\0')&&v>=0)return v;puts("Enter a valid non-negative amount.");}}
void readText(const char *p,char *o,int n){printf("%s",p);if(fgets(o,n,stdin)){o[strcspn(o,"\r\n")]=0;}}
void pauseScreen(void){char b[8];printf("\nPress ENTER...");fgets(b,sizeof b,stdin);}
static void dateNow(char *b){time_t t=time(NULL);struct tm *x=localtime(&t);strftime(b,16,"%Y-%m-%d",x);}
/* Compact RFC 1321 MD5 implementation. */
#define F(x,y,z) (((x)&(y))|(~(x)&(z)))
#define G(x,y,z) (((x)&(z))|((y)&~(z)))
#define H(x,y,z) ((x)^(y)^(z))
#define I(x,y,z) ((y)^((x)|~(z)))
#define ROT(x,n) (((x)<<(n))|((x)>>(32-(n))))
static const uint32_t K[64]={0xd76aa478,0xe8c7b756,0x242070db,0xc1bdceee,0xf57c0faf,0x4787c62a,0xa8304613,0xfd469501,0x698098d8,0x8b44f7af,0xffff5bb1,0x895cd7be,0x6b901122,0xfd987193,0xa679438e,0x49b40821,0xf61e2562,0xc040b340,0x265e5a51,0xe9b6c7aa,0xd62f105d,0x02441453,0xd8a1e681,0xe7d3fbc8,0x21e1cde6,0xc33707d6,0xf4d50d87,0x455a14ed,0xa9e3e905,0xfcefa3f8,0x676f02d9,0x8d2a4c8a,0xfffa3942,0x8771f681,0x6d9d6122,0xfde5380c,0xa4beea44,0x4bdecfa9,0xf6bb4b60,0xbebfbc70,0x289b7ec6,0xeaa127fa,0xd4ef3085,0x04881d05,0xd9d4d039,0xe6db99e5,0x1fa27cf8,0xc4ac5665,0xf4292244,0x432aff97,0xab9423a7,0xfc93a039,0x655b59c3,0x8f0ccc92,0xffeff47d,0x85845dd1,0x6fa87e4f,0xfe2ce6e0,0xa3014314,0x4e0811a1,0xf7537e82,0xbd3af235,0x2ad7d2bb,0xeb86d391};
static const int S[64]={7,12,17,22,7,12,17,22,7,12,17,22,7,12,17,22,5,9,14,20,5,9,14,20,5,9,14,20,5,9,14,20,4,11,16,23,4,11,16,23,4,11,16,23,4,11,16,23,6,10,15,21,6,10,15,21,6,10,15,21,6,10,15,21};
void md5String(const char *in,char out[33]){unsigned char msg[1024];size_t len=strlen(in),n=len;uint32_t a0=0x67452301,b0=0xefcdab89,c0=0x98badcfe,d0=0x10325476;int i,j;uint64_t bits=(uint64_t)len*8;if(n>900)n=900;memcpy(msg,in,n);msg[n++]=0x80;while(n%64!=56)msg[n++]=0;for(i=0;i<8;i++)msg[n++]=(unsigned char)(bits>>(8*i));for(i=0;i<(int)n;i+=64){uint32_t M[16],a=a0,b=b0,c=c0,d=d0;for(j=0;j<16;j++)M[j]=(uint32_t)msg[i+4*j]|((uint32_t)msg[i+4*j+1]<<8)|((uint32_t)msg[i+4*j+2]<<16)|((uint32_t)msg[i+4*j+3]<<24);for(j=0;j<64;j++){uint32_t f,g,tmp;if(j<16){f=F(b,c,d);g=j;}else if(j<32){f=G(b,c,d);g=(5*j+1)%16;}else if(j<48){f=H(b,c,d);g=(3*j+5)%16;}else{f=I(b,c,d);g=(7*j)%16;}tmp=d;d=c;c=b;b=b+ROT(a+f+K[j]+M[g],S[j]);a=tmp;}a0+=a;b0+=b;c0+=c;d0+=d;}sprintf(out,"%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x",a0&255,(a0>>8)&255,(a0>>16)&255,(a0>>24)&255,b0&255,(b0>>8)&255,(b0>>16)&255,(b0>>24)&255,c0&255,(c0>>8)&255,(c0>>16)&255,(c0>>24)&255,d0&255,(d0>>8)&255,(d0>>16)&255,(d0>>24)&255);}
void saveProducts(void){FILE*f=fopen("products.txt","w");int i;if(!f)return;for(i=0;i<productCount;i++)fprintf(f,"%d|%s|%s|%d|%.2f|%.2f|%.2f\n",products[i].id,products[i].name,products[i].category,products[i].qty,products[i].cost,products[i].price,products[i].offer);fclose(f);}
void saveAccounts(void){FILE*f;int i;f=fopen("owners.txt","w");if(f){for(i=0;i<ownerCount;i++)fprintf(f,"%s|%s|%s|%s\n",owners[i].username,owners[i].hash,owners[i].fullname,owners[i].shop);fclose(f);}f=fopen("customers.txt","w");if(f){for(i=0;i<customerCount;i++)fprintf(f,"%s|%s|%s|\n",customers[i].username,customers[i].hash,customers[i].fullname);fclose(f);}}
void saveSales(void){FILE*f=fopen("sales.txt","w");int i;if(!f)return;for(i=0;i<saleCount;i++)fprintf(f,"%d|%d|%s|%s|%s|%d|%.2f|%.2f|%s|%s|%s\n",sales[i].id,sales[i].productId,sales[i].product,sales[i].customer,sales[i].shop,sales[i].qty,sales[i].total,sales[i].paid,sales[i].date,sales[i].customerUsername,sales[i].ownerUsername);fclose(f);}
void saveEMI(void){FILE*f=fopen("emi.txt","w");int i;if(!f)return;for(i=0;i<emiCount;i++)fprintf(f,"%d|%d|%s|%s|%d|%.2f|%.2f|%s\n",emis[i].id,emis[i].productId,emis[i].customer,emis[i].product,emis[i].months,emis[i].monthly,emis[i].total,emis[i].date);fclose(f);}
void seedProducts(void){
 const char *names[5][10]={
  {"Rice","Soybean Oil","Sugar","Salt","Flour","Lentils","Chickpeas","Milk Powder","Tea","Spices"},
  {"Laptop","Mouse","Keyboard","Monitor","Headphone","Router","USB Drive","SSD","Webcam","Printer"},
  {"Paracetamol","ORS","Bandage","Antiseptic","Vitamin C","Thermometer","Hand Sanitizer","Cotton","Gauze","First Aid Kit"},
  {"T-Shirt","Jeans","Shirt","Panjabi","Saree","Hijab","Scarf","Jacket","Kameez","Socks"},
  {"Pen","Pencil","Notebook","Eraser","Marker","Calculator","File Folder","Ruler","Stapler","Art Paper"}
 };
 double prices[5][10]={
  {80,180,120,35,65,140,110,650,220,90},
  {55000,500,1200,14000,1800,2500,650,8500,2200,12500},
  {5,25,35,120,150,450,180,80,60,550},
  {350,900,650,1200,2500,300,250,1800,950,120},
  {15,10,80,8,50,850,35,20,180,25}
 };
 const char *cats[5]={"Grocery","IT & Electronics","Medical","Clothing","Stationery"};
 int i,j;
 for(i=0;i<5;i++) for(j=0;j<10;j++){
  Product *x=&products[productCount++]; x->id=productCount;
  strcpy(x->name,names[i][j]); strcpy(x->category,cats[i]);
  x->qty=20+(j%5)*5; x->cost=prices[i][j]*.75; x->price=prices[i][j];
  x->offer=(j%4==0)?5:0;
 }
}
static void seedDemoAccountsAndSales(void){
 int i,c,p,t;
 /* Clearly labelled fictional accounts make the three modules testable immediately. */
 if(ownerCount==0){
  const char *shops0[]={"Grocery","IT & Electronics","Medical","Clothing","Stationery"};
  for(i=0;i<5;i++){ Account *a=&owners[ownerCount++];
   sprintf(a->username,"owner%d",i+1); strcpy(a->fullname,(const char*[]){"Arif Hossain","Nabila Rahman","Sajid Ahmed","Maliha Islam","Fahim Chowdhury"}[i]);
   strcpy(a->shop,shops0[i]); md5String("owner123",a->hash);
  } saveAccounts();
 }
 if(customerCount==0){
  for(i=0;i<10;i++){ Account *a=&customers[customerCount++];
   sprintf(a->username,"customer%d",i+1); strcpy(a->fullname,(const char*[]){"Ayesha Rahman","Tanvir Ahmed","Nusrat Jahan","Sakib Hasan","Farhana Akter","Imran Hossain","Sadia Islam","Mehedi Hasan","Rafiul Karim","Tanjila Sultana"}[i]);
   strcpy(a->shop,""); md5String("cust123",a->hash);
  } saveAccounts();
 }
 /* 300 fictional sample transactions: 60 per category, across November 2026.
    Customer 1-8 purchase; Customer 9-10 intentionally have no purchase. */
 if(saleCount==0 && productCount>=50){
  const char *cats0[]={"Grocery","IT & Electronics","Medical","Clothing","Stationery"};
  const int quantities[]={2,3,4,2,3,4};
  for(c=0;c<5;c++) for(p=0;p<10;p++) for(t=0;t<6;t++){
   int pi=c*10+p, qty=quantities[t], day=1+((p*3+t*5+c*2)%30);
   double total,ratio; Product *pr=&products[pi]; Sale *sl;
   if(saleCount>=MAX_SALES || pr->qty<qty) continue;
   sl=&sales[saleCount++]; memset(sl,0,sizeof(*sl)); sl->id=saleCount; sl->productId=pr->id;
   strcpy(sl->product,pr->name); strcpy(sl->customer,customers[(p+t+c)%8].fullname);
   strcpy(sl->customerUsername,customers[(p+t+c)%8].username); strcpy(sl->ownerUsername,owners[c].username);
   strcpy(sl->shop,cats0[c]); sl->qty=qty;
   total=qty*pr->price*(1-pr->offer/100.0); sl->total=total;
   ratio=(t%4==0)?1.0:((t%4==1)?0.50:((t%4==2)?0.75:0.90));
   sl->paid=total*ratio;
   sprintf(sl->date,"2026-11-%02d",day);
   pr->qty-=qty;
  }
  saveProducts(); saveSales();
 }
}

void clearScreen(void){
#ifdef _WIN32
    system("cls");
#else
    /* ANSI clear works in most Code::Blocks terminals on Linux/macOS. */
    printf("\033[2J\033[H");
    fflush(stdout);
#endif
}
void openBrowserDashboard(void){
#ifdef _WIN32
    system("start \"\" \"dashboard.html\"");
#elif __APPLE__
    system("open dashboard.html");
#else
    system("xdg-open dashboard.html >/dev/null 2>&1 &");
#endif
    puts("Opening ShopStock browser dashboard... If it does not open, double-click dashboard.html.");
}
void initSystem(void){FILE*f;char line[512];productCount=ownerCount=customerCount=saleCount=emiCount=0;f=fopen("products.txt","r");if(f){while(fgets(line,sizeof line,f)&&productCount<MAX_PRODUCTS){Product*p=&products[productCount];if(sscanf(line,"%d|%63[^|]|%31[^|]|%d|%lf|%lf|%lf",&p->id,p->name,p->category,&p->qty,&p->cost,&p->price,&p->offer)==7)productCount++;}fclose(f);}if(!productCount){seedProducts();saveProducts();}
#define LOADACC(file,arr,count) f=fopen(file,"r");if(f){while(fgets(line,sizeof line,f)&&(count)<MAX_USERS){Account*a=&arr[count];if(sscanf(line,"%63[^|]|%32[^|]|%63[^|]|%31[^|]",a->username,a->hash,a->fullname,a->shop)>=3){a->shop[strcspn(a->shop,"\r\n")]=0;(count)++;}}fclose(f);}
LOADACC("owners.txt",owners,ownerCount);LOADACC("customers.txt",customers,customerCount);
/* Upgrade older placeholder demo names to readable fictional sample names. */
{
 const char *cn[]={"Ayesha Rahman","Tanvir Ahmed","Nusrat Jahan","Sakib Hasan","Farhana Akter","Imran Hossain","Sadia Islam","Mehedi Hasan","Rafiul Karim","Tanjila Sultana"};
 const char *on[]={"Arif Hossain","Nabila Rahman","Sajid Ahmed","Maliha Islam","Fahim Chowdhury"};
 int changed=0,k;
 for(k=0;k<customerCount;k++) if(!strncmp(customers[k].fullname,"Demo Customer ",14) && k<10){strcpy(customers[k].fullname,cn[k]);changed=1;}
 for(k=0;k<saleCount;k++) if(!strncmp(sales[k].customer,"Demo Customer ",14)){
  int ix=atoi(sales[k].customer+14)-1;
  if(ix>=0 && ix<10){strcpy(sales[k].customer,cn[ix]);changed=1;}
 }
 for(k=0;k<ownerCount;k++) if(!strncmp(owners[k].fullname,"Demo Owner ",11) && k<5){strcpy(owners[k].fullname,on[k]);changed=1;}
 if(changed){saveAccounts();saveSales();}
}
if(!usernameTaken("admin")){/* admin is intentionally not stored in editable account files */}
f=fopen("sales.txt","r");if(f){while(fgets(line,sizeof line,f)&&saleCount<MAX_SALES){Sale*s=&sales[saleCount];{int n=sscanf(line,"%d|%d|%63[^|]|%63[^|]|%31[^|]|%d|%lf|%lf|%15[^|]|%63[^|]|%63s",&s->id,&s->productId,s->product,s->customer,s->shop,&s->qty,&s->total,&s->paid,s->date,s->customerUsername,s->ownerUsername);if(n>=9){s->date[strcspn(s->date,"\r\n")]=0;if(n<10)s->customerUsername[0]=0;if(n<11)s->ownerUsername[0]=0;saleCount++;}}}fclose(f);}
f=fopen("emi.txt","r");if(f){while(fgets(line,sizeof line,f)&&emiCount<MAX_EMI){EMI*e=&emis[emiCount];if(sscanf(line,"%d|%d|%63[^|]|%63[^|]|%d|%lf|%lf|%15s",&e->id,&e->productId,e->customer,e->product,&e->months,&e->monthly,&e->total,e->date)==8)emiCount++;}fclose(f);}
/* Update older saved transactions that still contain numbered placeholder names. */
{
 const char *cn[]={"Ayesha Rahman","Tanvir Ahmed","Nusrat Jahan","Sakib Hasan","Farhana Akter","Imran Hossain","Sadia Islam","Mehedi Hasan","Rafiul Karim","Tanjila Sultana"};
 int k,changedSales=0;
 for(k=0;k<saleCount;k++) if(!strncmp(sales[k].customer,"Demo Customer ",14)){
  int ix=atoi(sales[k].customer+14)-1;
  if(ix>=0 && ix<10){strcpy(sales[k].customer,cn[ix]);changedSales=1;}
 }
 if(changedSales) saveSales();
}
/* Link legacy sale records after demo-name migration so old dues are visible to all actors. */
{int k,j,changed=0;for(k=0;k<saleCount;k++){
 if(!sales[k].customerUsername[0])for(j=0;j<customerCount;j++)if(!strcmp(sales[k].customer,customers[j].fullname)){strcpy(sales[k].customerUsername,customers[j].username);changed=1;break;}
 if(!sales[k].ownerUsername[0])for(j=0;j<ownerCount;j++)if(!strcmp(sales[k].shop,owners[j].shop)){strcpy(sales[k].ownerUsername,owners[j].username);changed=1;break;}
 }if(changed)saveSales();}
seedDemoAccountsAndSales();
}
int usernameTaken(const char*n){int i;for(i=0;i<ownerCount;i++)if(!strcmp(owners[i].username,n))return 1;for(i=0;i<customerCount;i++)if(!strcmp(customers[i].username,n))return 1;return !strcmp(n,"admin");}
int loginAccount(Account*a,int count,const char*role){char u[NAME_LEN],p[100],h[33];int i;readText("Username: ",u,sizeof u);readText("Password: ",p,sizeof p);md5String(p,h);for(i=0;i<count;i++)if(!strcmp(a[i].username,u)&&!strcmp(a[i].hash,h)){printf("Welcome, %s (%s)\n",a[i].fullname,role);return i;}puts("Incorrect username or password.");return -1;}
void registerOwner(void){Account*a;char p[100];if(ownerCount>=MAX_USERS)return;a=&owners[ownerCount];readText("Full name: ",a->fullname,sizeof a->fullname);readText("Username: ",a->username,sizeof a->username);if(!a->username[0]||usernameTaken(a->username)){puts("Username empty/already exists.");return;}chooseShop(a->shop);readText("Create password: ",p,sizeof p);if(!p[0])return;md5String(p,a->hash);ownerCount++;saveAccounts();puts("Owner account created.");}
void registerCustomer(void){Account*a;char p[100];if(customerCount>=MAX_USERS)return;a=&customers[customerCount];readText("Full name: ",a->fullname,sizeof a->fullname);readText("Username: ",a->username,sizeof a->username);if(!a->username[0]||usernameTaken(a->username)){puts("Username empty/already exists.");return;}strcpy(a->shop,"");readText("Create password: ",p,sizeof p);if(!p[0])return;md5String(p,a->hash);customerCount++;saveAccounts();puts("Customer account created.");}
void changePassword(Account*a){char old[100],nw[100],h[33];readText("Current password: ",old,sizeof old);md5String(old,h);if(strcmp(h,a->hash)){puts("Current password incorrect.");return;}readText("New password: ",nw,sizeof nw);if(strlen(nw)<4){puts("Use at least 4 characters.");return;}md5String(nw,a->hash);saveAccounts();puts("Password changed. Hash saved in account text file.");}
void chooseShop(char*s){int i;for(i=0;i<5;i++)printf("%d. %s\n",i+1,shops[i]);i=readInt("Shop category: ");if(i<1||i>5){puts("Invalid category.");strcpy(s,shops[0]);}else strcpy(s,shops[i-1]);}
void showProducts(const char*shop){int i;printf("\n%-4s %-20s %-18s %7s %10s %8s %12s\n","ID","Product","Category","Stock","Price","Offer","Final price");for(i=0;i<productCount;i++){Product*p=&products[i];double final=p->price*(1-p->offer/100);if(shop&&strcmp(shop,p->category))continue;printf("%-4d %-20s %-18s %7d %10.2f %7.1f%% %12.2f\n",p->id,p->name,p->category,p->qty,p->price,p->offer,final);}}
void showOwnerDashboard(const Account *a){
 int i,j,productTotal=0,transactions=0,units=0,lowStock=0,active=0;
 int sold[MAX_PRODUCTS]={0},uniqueCount=0;
 char uniqueCustomers[MAX_USERS][NAME_LEN];
 double revenue=0,paid=0,due=0,grossProfit=0;
 printf("\n============================================================\n");
 printf("                 SHOP OWNER DASHBOARD\n");
 printf("              %s | %s\n",a->fullname,a->shop);
 printf("============================================================\n");
 for(i=0;i<productCount;i++) if(!strcmp(products[i].category,a->shop)){
  productTotal++; if(products[i].qty<=5) lowStock++;
 }
 for(i=0;i<saleCount;i++) if(!strcmp(sales[i].shop,a->shop)&&(!sales[i].ownerUsername[0]||!strcmp(sales[i].ownerUsername,a->username))){
  int pi=-1;
  transactions++; units+=sales[i].qty; revenue+=sales[i].total; paid+=sales[i].paid;
  due+=sales[i].total-sales[i].paid;
  for(j=0;j<productCount;j++) if(products[j].id==sales[i].productId){pi=j;break;}
  if(pi>=0){sold[pi]+=sales[i].qty;grossProfit+=sales[i].total-(products[pi].cost*sales[i].qty);}
  for(j=0;j<uniqueCount;j++) if(!strcmp(uniqueCustomers[j],sales[i].customer)) break;
  if(j==uniqueCount && uniqueCount<MAX_USERS){strcpy(uniqueCustomers[uniqueCount++],sales[i].customer);}
 }
 active=uniqueCount;
 printf("Products: %-5d  Sales Transactions: %-5d  Units Sold: %d\n",productTotal,transactions,units);
 printf("Active Customers: %-5d  Low Stock Items (<=5): %d\n",active,lowStock);
 printf("------------------------------------------------------------\n");
 printf("Total Sales Revenue : %10.2f BDT\n",revenue);
 printf("Amount Collected    : %10.2f BDT\n",paid);
 printf("Outstanding Due     : %10.2f BDT\n",due);
 printf("Estimated Gross Profit: %8.2f BDT\n",grossProfit);
 printf("------------------------------------------------------------\n");
 puts("TOP SELLING PRODUCTS");
 for(i=0;i<3;i++){
  int best=-1;
  for(j=0;j<productCount;j++) if(!strcmp(products[j].category,a->shop) && sold[j]>0 && (best<0 || sold[j]>sold[best])) best=j;
  if(best<0) break;
  printf("  %d. %-20s %d units sold\n",i+1,products[best].name,sold[best]);
  sold[best]=-1;
 }
 puts("RECENT SALES");
 {
  int shown=0;
  for(i=saleCount-1;i>=0 && shown<5;i--) if(!strcmp(sales[i].shop,a->shop)){
   printf("  #%d %-18s | %-18s | Qty %d | %.2f BDT | %s\n",sales[i].id,sales[i].customer,sales[i].product,sales[i].qty,sales[i].total,sales[i].date);
   shown++;
  }
  if(!shown) puts("  No sales recorded yet.");
 }
 puts("============================================================");
}

static void chartBar(const char *label,double value,double maxValue){
 int n=(maxValue>0)?(int)(value/maxValue*30):0, k;
 if(n>30) n=30;
 printf("%-20s | ",label);
 for(k=0;k<n;k++) putchar('#');
 printf(" %.2f BDT\n",value);
}
void showAdminAnalytics(void){
 const char *cats[]={"Grocery","IT & Electronics","Medical","Clothing","Stationery"};
 double rev[5]={0},stock[5]={0},maxRev=0,maxStock=0; int i,j;
 for(i=0;i<productCount;i++)for(j=0;j<5;j++)if(!strcmp(products[i].category,cats[j]))stock[j]+=products[i].qty;
 for(i=0;i<saleCount;i++)for(j=0;j<5;j++)if(!strcmp(sales[i].shop,cats[j]))rev[j]+=sales[i].total;
 for(j=0;j<5;j++){if(rev[j]>maxRev)maxRev=rev[j];if(stock[j]>maxStock)maxStock=stock[j];}
 puts("\n========== ADMIN BUSINESS VISUALIZATION ==========");
 puts("CATEGORY-WISE SALES REVENUE");for(j=0;j<5;j++)chartBar(cats[j],rev[j],maxRev);
 puts("\nCURRENT STOCK DISTRIBUTION (UNITS)");for(j=0;j<5;j++){
  int n=maxStock>0?(int)(stock[j]/maxStock*30):0,k;printf("%-20s | ",cats[j]);for(k=0;k<n;k++)putchar('#');printf(" %.0f units\n",stock[j]);
 }
 puts("Note: Charts are calculated from saved demo/real records.");
}
void showOwnerAnalytics(const Account *a){
 double rev=0,maxRev=0,monthly[12]={0}; int i,j,month; char label[NAME_LEN];
 int sold[MAX_PRODUCTS]={0};
 for(i=0;i<saleCount;i++)if(!strcmp(sales[i].shop,a->shop)){
  rev+=sales[i].total;
  if(strlen(sales[i].date)>=7){month=(sales[i].date[5]-'0')*10+(sales[i].date[6]-'0');if(month>=1&&month<=12)monthly[month-1]+=sales[i].total;}
  for(j=0;j<productCount;j++)if(products[j].id==sales[i].productId){sold[j]+=sales[i].qty;break;}
 }
 puts("\n========== OWNER SHOP ANALYTICS ==========");printf("Shop: %s | Total revenue: %.2f BDT\n",a->shop,rev);
 puts("PRODUCT-WISE UNITS SOLD");
 {int shown=0;for(i=0;i<productCount;i++)if(!strcmp(products[i].category,a->shop)&&sold[i]>0){
  int k,n=0;for(j=0;j<productCount;j++)if(!strcmp(products[j].category,a->shop)&&sold[j]>sold[i])n++;
  if(n<5){printf("%-20s | ",products[i].name);for(k=0;k<sold[i]&&k<30;k++)putchar('#');printf(" %d units\n",sold[i]);shown++;}
 }}
 puts("MONTHLY REVENUE (BASED ON SALE DATE)");
 for(i=0;i<12;i++)if(monthly[i]>maxRev)maxRev=monthly[i];
 for(i=0;i<12;i++){sprintf(label,"Month %02d",i+1);chartBar(label,monthly[i],maxRev);}
}
void showCustomerAnalytics(const Account *a){
 const char *cats[]={"Grocery","IT & Electronics","Medical","Clothing","Stationery"};
 double spend[5]={0},total=0,maxSpend=0;int i,j,tx=0,units=0;
 for(i=0;i<saleCount;i++)if(!strcmp(sales[i].customer,a->fullname)){
  total+=sales[i].total;tx++;units+=sales[i].qty;
  for(j=0;j<5;j++)if(!strcmp(sales[i].shop,cats[j]))spend[j]+=sales[i].total;
 }
 for(j=0;j<5;j++)if(spend[j]>maxSpend)maxSpend=spend[j];
 puts("\n========== MY PURCHASE ANALYTICS ==========");
 printf("Customer: %s\nTotal spent: %.2f BDT | Orders: %d | Units: %d\n",a->fullname,total,tx,units);
 puts("CATEGORY-WISE PURCHASE SPENDING");for(j=0;j<5;j++)chartBar(cats[j],spend[j],maxSpend);
 puts("Only purchases recorded under your customer account are included.");
}

void addProduct(const char*shop){Product*p;if(productCount>=MAX_PRODUCTS)return;p=&products[productCount];p->id=productCount?products[productCount-1].id+1:1;strcpy(p->category,shop);readText("Product name: ",p->name,sizeof p->name);p->qty=readInt("Opening stock: ");p->cost=readDouble("Cost price: ");p->price=readDouble("Selling price: ");p->offer=readDouble("Offer percentage (0-90): ");if(p->qty<0||p->price<p->cost||p->offer>90){puts("Invalid values.");return;}productCount++;saveProducts();puts("Product added.");}
void stockUpdate(const char*shop){int id,i,q,mode;showProducts(shop);id=readInt("Product ID: ");for(i=0;i<productCount;i++)if(products[i].id==id&&!strcmp(products[i].category,shop))break;if(i==productCount){puts("Not found.");return;}mode=readInt("1 Stock IN, 2 Stock OUT: ");q=readInt("Quantity: ");if(q<=0||(mode==2&&q>products[i].qty)||(mode!=1&&mode!=2)){puts("Invalid stock update.");return;}products[i].qty+=(mode==1?q:-q);saveProducts();}
static int customerIndexByUsername(const char *u){int i;for(i=0;i<customerCount;i++)if(!strcmp(customers[i].username,u))return i;return -1;}
static int ownerIndexByUsername(const char *u){int i;for(i=0;i<ownerCount;i++)if(!strcmp(owners[i].username,u))return i;return -1;}
static void appendPayment(int saleId,const char *cu,const char *ou,double amount){FILE*f=fopen("payments.txt","a");char dt[16];if(!f)return;dateNow(dt);fprintf(f,"%d|%s|%s|%.2f|%s\n",saleId,cu?cu:"",ou?ou:"",amount,dt);fclose(f);}
void sellProduct(const char*shop,const char*customer,const char*customerUsername,const char*ownerUsername){
 int id,i,q,ci=-1,oi=-1,mode; double total,paid; char cname[NAME_LEN],cu[NAME_LEN],ou[NAME_LEN],dt[16];
 (void)customer; showProducts(shop); id=readInt("Product ID: ");
 for(i=0;i<productCount;i++)if(products[i].id==id&&(!shop||!strcmp(products[i].category,shop)))break;
 if(i==productCount||products[i].qty<=0){puts("Product unavailable.");return;}
 q=readInt("Quantity: ");if(q<=0||q>products[i].qty){puts("Insufficient stock.");return;}
 if(customerUsername&&*customerUsername){ci=customerIndexByUsername(customerUsername);if(ci<0){puts("Customer account not found.");return;}strcpy(cname,customers[ci].fullname);strcpy(cu,customers[ci].username);}
 else {readText("Registered customer username: ",cu,sizeof cu);ci=customerIndexByUsername(cu);if(ci<0){puts("Customer must register first so the purchase and due can be linked to the correct account.");return;}strcpy(cname,customers[ci].fullname);}
 if(ownerUsername&&*ownerUsername){oi=ownerIndexByUsername(ownerUsername);if(oi<0){puts("Shop owner account not found.");return;}strcpy(ou,owners[oi].username);}
 else {int matches[MAX_USERS],mc=0,k;for(k=0;k<ownerCount;k++)if(!strcmp(owners[k].shop,products[i].category))matches[mc++]=k;if(mc<1){puts("No registered owner found for this shop category.");return;}if(mc==1)oi=matches[0];else{puts("Select the shop owner:");for(k=0;k<mc;k++)printf("%d. %s (%s)\n",k+1,owners[matches[k]].fullname,owners[matches[k]].username);k=readInt("Owner: ");if(k<1||k>mc){puts("Invalid owner selection.");return;}oi=matches[k-1];}strcpy(ou,owners[oi].username);}
 if(strcmp(owners[oi].shop,products[i].category)){puts("Selected owner does not own this shop category.");return;}
 total=q*products[i].price*(1-products[i].offer/100.0);puts("\n============== CART CHECKOUT ==============");printf("Product: %s | Category: %s | Quantity: %d\n",products[i].name,products[i].category,q);printf("Shop Owner: %s\n",owners[oi].fullname);printf("Total payable: %.2f BDT\n",total);
 puts("1. FULL PAYMENT");puts("2. BAKI DEO (Pay part now, remaining due later)");mode=readInt("Choose payment option: ");
 if(mode==1)paid=total;else if(mode==2)paid=readDouble("Pay now amount (BDT): ");else{puts("Invalid payment option.");return;}
 if(paid>total||paid<=0||(mode==2&&paid>=total)){puts("For BAKI DEO, pay an amount less than the total. No sale was created.");return;}
 if(saleCount>=MAX_SALES){puts("Sales storage is full.");return;}
 products[i].qty-=q;Sale*s=&sales[saleCount++];memset(s,0,sizeof(*s));s->id=saleCount;s->productId=id;
 strcpy(s->product,products[i].name);strcpy(s->customer,cname);strcpy(s->shop,products[i].category);strcpy(s->customerUsername,cu);strcpy(s->ownerUsername,ou);
 s->qty=q;s->total=total;s->paid=paid;dateNow(dt);strcpy(s->date,dt);saveProducts();saveSales();
 if(paid>0)appendPayment(s->id,cu,ou,paid);
 printf("Sale complete. Customer: %s | Shop Owner: %s | Paid: %.2f BDT | Due: %.2f BDT | Status: %s\n",cname,owners[oi].fullname,paid,total-paid,(total-paid<0.005)?"PAID":"PARTIAL / DUE");
}

void showDueRecords(const char *customerUsername,const char *ownerUsername,const char *shop){int i,found=0;double dueTotal=0;puts("\n================ OUTSTANDING DUES ================");
 for(i=0;i<saleCount;i++){Sale*s=&sales[i];double due=s->total-s->paid;int customerMatch=!customerUsername||!customerUsername[0]||!strcmp(s->customerUsername,customerUsername)||(!s->customerUsername[0]&&customerUsername&&customerIndexByUsername(customerUsername)>=0&&!strcmp(s->customer,customers[customerIndexByUsername(customerUsername)].fullname));
  if(due>0.004&&customerMatch&&(!ownerUsername||!ownerUsername[0]||!strcmp(s->ownerUsername,ownerUsername)||(!s->ownerUsername[0]&&shop&&!strcmp(s->shop,shop)))&&(!shop||!strcmp(s->shop,shop))){printf("Sale #%d | Customer: %s (%s) | Owner: %s | %s / %s | Total %.2f | Paid %.2f | Due %.2f | %s\n",s->id,s->customer,s->customerUsername[0]?s->customerUsername:"legacy",s->ownerUsername[0]?s->ownerUsername:"legacy",s->shop,s->product,s->total,s->paid,due,s->date);dueTotal+=due;found=1;}}
 if(!found) puts("No outstanding due found.");
 printf("TOTAL OUTSTANDING: %.2f BDT\n",dueTotal);
}

void collectDuePayment(const char *customerUsername,const char *ownerUsername,const char *shop){int id,i;double amount,due;Sale*s=NULL;showDueRecords(customerUsername,ownerUsername,shop);id=readInt("Enter Sale ID for payment: ");for(i=0;i<saleCount;i++)if(sales[i].id==id){s=&sales[i];break;}if(!s){puts("Sale not found.");return;}
 if(customerUsername&&*customerUsername&&strcmp(s->customerUsername,customerUsername)){puts("This sale does not belong to your customer account.");return;}
 if(ownerUsername&&*ownerUsername&&strcmp(s->ownerUsername,ownerUsername)){puts("This sale does not belong to your shop owner account.");return;}
 if(shop&&strcmp(s->shop,shop)){puts("This sale is outside your shop category.");return;}
 due=s->total-s->paid;if(due<=0.004){puts("This sale is already fully paid.");return;}printf("Current due: %.2f BDT\n",due);amount=readDouble("Amount received now: ");if(amount<=0||amount>due){puts("Invalid payment amount.");return;}
 s->paid+=amount;appendPayment(s->id,s->customerUsername,s->ownerUsername,amount);saveSales();printf("Payment saved. Remaining due: %.2f BDT\n",s->total-s->paid);}

void showPaymentHistory(const char *customerUsername,const char *ownerUsername,const char *shop){FILE*f=fopen("payments.txt","r");char line[256],cu[NAME_LEN],ou[NAME_LEN],dt[16];int sid,found=0;double amount;if(!f){puts("No payment history yet.");return;}puts("\n================ PAYMENT HISTORY ================");while(fgets(line,sizeof line,f)){if(sscanf(line,"%d|%63[^|]|%63[^|]|%lf|%15s",&sid,cu,ou,&amount,dt)==5){int i;for(i=0;i<saleCount;i++)if(sales[i].id==sid&&(!customerUsername||!customerUsername[0]||!strcmp(sales[i].customerUsername,customerUsername))&&(!ownerUsername||!ownerUsername[0]||!strcmp(sales[i].ownerUsername,ownerUsername))&&(!shop||!strcmp(sales[i].shop,shop))){printf("Sale #%d | Customer %s | Owner %s | Paid %.2f BDT | %s\n",sid,sales[i].customer,ou,amount,dt);found=1;break;}}}fclose(f);if(!found)puts("No matching payment history.");}

void showSales(const char*shop,const char*ownerUsername){
 int i,found=0; double total=0,paid=0;
 puts("\n+------------------------------------------------------------------------------------------------+");
 puts("|                                  SALES HISTORY & REVENUE                                       |");
 puts("+------+------------+----------------------+----------------------+-----+------------+------------+------------+");
 puts("| ID   | Date       | Customer             | Product              | Qty | Total (BDT)| Paid (BDT) | Due (BDT)  |");
 puts("+------+------------+----------------------+----------------------+-----+------------+------------+------------+");
 for(i=0;i<saleCount;i++) if((!shop||!strcmp(sales[i].shop,shop))&&(!ownerUsername||!ownerUsername[0]||!strcmp(sales[i].ownerUsername,ownerUsername))){
  printf("| %-4d | %-10s | %-20.20s | %-20.20s | %3d | %10.2f | %10.2f | %10.2f |\n",sales[i].id,sales[i].date,sales[i].customer,sales[i].product,sales[i].qty,sales[i].total,sales[i].paid,sales[i].total-sales[i].paid);
  total+=sales[i].total; paid+=sales[i].paid; found=1;
 }
 if(!found) puts("|                                No sales have been recorded yet.                                |");
 puts("+------+------------+----------------------+----------------------+-----+------------+------------+");
 printf("  TOTAL REVENUE : %12.2f BDT\n  COLLECTED     : %12.2f BDT\n  OUTSTANDING   : %12.2f BDT\n",total,paid,total-paid);
}

void showMonthlyReport(const char *shop,const char *customer,const char *ownerUsername){
 int month,year,i,j,found=0; double total=0,paid=0; char key[8];
 month=readInt("Report month (1-12): "); year=readInt("Report year (e.g. 2026): ");
 if(month<1||month>12||year<2000||year>2100){puts("Invalid month/year.");return;}
 sprintf(key,"%04d-%02d",year,month);
 puts("\n+------------------------------------------------------------------------------------------------+");
 printf("|                              MONTHLY SALES REPORT : %-12s                         |\n",key);
 puts("+----------------------+----------------------+------------+-----+------------+------------+------------+");
 puts("| Customer             | Product              | Date       | Qty | Total (BDT)| Paid (BDT) | Due (BDT)  |");
 puts("+----------------------+----------------------+------------+-----+------------+------------+------------+");
 for(i=0;i<saleCount;i++) if(!strncmp(sales[i].date,key,7) && (!shop||!strcmp(shop,sales[i].shop)) && (!customer||!strcmp(customer,sales[i].customer)) && (!ownerUsername||!ownerUsername[0]||!strcmp(ownerUsername,sales[i].ownerUsername))){
  printf("| %-20.20s | %-20.20s | %-10s | %3d | %10.2f | %10.2f | %10.2f |\n",sales[i].customer,sales[i].product,sales[i].date,sales[i].qty,sales[i].total,sales[i].paid,sales[i].total-sales[i].paid);
  total+=sales[i].total; paid+=sales[i].paid; found=1;
 }
 if(!found) puts("|                                  No purchases recorded for this period.                       |");
 puts("+----------------------+----------------------+------------+-----+------------+------------+------------+");
 printf("  TOTAL SALES : %12.2f BDT     COLLECTED : %12.2f BDT     DUE : %12.2f BDT\n",total,paid,total-paid);
 if(!customer){
  puts("\nCUSTOMER ACTIVITY SUMMARY");
  puts("+------------------------------+------------------+");
  puts("| Customer                     | Monthly Activity  |");
  puts("+------------------------------+------------------+");
  for(i=0;i<customerCount;i++){
   int bought=0;
   for(j=0;j<saleCount;j++) if(!strncmp(sales[j].date,key,7) && !strcmp(sales[j].customer,customers[i].fullname) && (!shop||!strcmp(shop,sales[j].shop)) && (!ownerUsername||!ownerUsername[0]||!strcmp(ownerUsername,sales[j].ownerUsername))){bought=1;break;}
   printf("| %-28.28s | %-16s |\n",customers[i].fullname,bought?"Purchased":"No purchase");
  }
  puts("+------------------------------+------------------+");
 }
 puts("Note: Initial November 2026 entries are fictional sample/demo records.");
}

void buyEMI(const char*customer){int id,i,m;double price;char dt[16];showProducts("IT & Electronics");id=readInt("Electronics product ID: ");for(i=0;i<productCount;i++)if(products[i].id==id&&!strcmp(products[i].category,"IT & Electronics"))break;if(i==productCount||products[i].qty<1){puts("Product unavailable.");return;}m=readInt("EMI months (3/6/9/12): ");if(m!=3&&m!=6&&m!=9&&m!=12){puts("Invalid duration.");return;}if(emiCount>=MAX_EMI)return;price=products[i].price*(1-products[i].offer/100);EMI*e=&emis[emiCount++];e->id=emiCount;e->productId=id;strcpy(e->customer,customer);strcpy(e->product,products[i].name);e->months=m;e->total=price;e->monthly=price/m;dateNow(dt);strcpy(e->date,dt);products[i].qty--;saveProducts();saveEMI();printf("EMI recorded: total %.2f; %d monthly instalments of %.2f BDT (demo, no bank integration).\n",price,m,e->monthly);}
void showEMI(const char*c){int i,found=0;for(i=0;i<emiCount;i++)if(!c||!strcmp(c,emis[i].customer)){printf("EMI #%d | %s | %d months | total %.2f | monthly %.2f | %s\n",emis[i].id,emis[i].product,emis[i].months,emis[i].total,emis[i].monthly,emis[i].customer);found=1;}if(!found)puts("No EMI records.");}

//vi har i det stora hela jobbat samtidigt tillsammans för att förstå hela koden

////////////////IF MELVIN CONTRIBUTED TO THE CODE CODE SNIPPET YOU'll SSE  //MELVINWASHERE
///////////////IF TILDA CONTRIBUTED TO THE CODE YOU WILL SE ->//TILDAHERE





#include <string.h>
//några funktioner som vi får använda
extern void printc(char s); /// skriva ut en char
extern void print(char*s); ///skriva ut en textsträng
extern void print_dec(unsigned int x); /// konvertar ett 32-bitars tall till decimalform
extern void print_hex32(unsigned int x); /// konverterar ett 32-bitars tal hexadecimal
extern void delay(int);// 
extern void enable_interrupt(void);
//filer med funktioner och datastrukturer
#include "logo.h"
#include "grafik_funktioner.h" 

//MELVINWASHERE
volatile int* GPIO_DATA = (volatile int*) 0x040000e0;/// buttons = *GPIO_DATA & 0x1F; mask tal 1,2,4,8,16 Melvin
volatile int* GPIO_DIR  = (volatile int*) 0x040000e4;/// vi måste sätta på *GPIO_DIR &= ~0x1F;    Melvil

volatile unsigned short* TIMER_STATUS  = (volatile unsigned short*) 0x04000020;   //melvin
volatile unsigned short* TIMER_CONTROL = (volatile unsigned short*) 0x04000024;//melvin
volatile unsigned short* TIMER_PERIODL = (volatile unsigned short*) 0x04000028; //melvin
volatile unsigned short* TIMER_PERIODH = (volatile unsigned short*) 0x0400002c; //melvin

volatile int  *VGA_CTRL = (volatile int*) 0x04000100;  //melvin
volatile char *frame_a  = (volatile char*) 0x08000000;  //melvin
volatile char *frame_b  = (volatile char*) 0x08012C00;  //melvin
   // 0x08000000 + 320*240

   //TILDAHERE
#define ENTER 1
#define RIGHT 4
#define UPP 8
#define LEFT 2
#define DOWN 16

//MELVINWASHERE
void Dubbel_buff(void) {
    VGA_CTRL[1] = (unsigned int) frame_a;     /// visa  bild A
    VGA_CTRL[0] = 0;
    while (VGA_CTRL[3] & 1) { }             //////.  vänta  tills det är gjort
    VGA = frame_b;                            //.   // och rita  i bild  B
}
//MELVINWASHERE
/* Visar bilden vi just ritat klart och byter till att rita i den andra */
void swap_buffers(void) {
    VGA_CTRL[1] = (unsigned int) VGA;         //  den färdiga bilden   blir den som visas
    VGA_CTRL[0] = 0;                          //  be om byte (gör. s när skärmen ritat klart)
    while (VGA_CTRL[3] & 1) { }
   if (VGA == frame_a) {
    VGA = frame_b;                        // vi ritade i A,rita nästa i B
   } else {
      VGA = frame_a;                        // vi ritade i B, rita nästa i A
}
}


/// TIMER////---------------------------------------------------
int tiondelar = 0;        
int sekunder = 0;          
   //MELVINWASHERE            
void starta_timer(void) {
    *TIMER_CONTROL = 8;            //  stoppa först om den redan gick
    tiondelar = 0;
    sekunder = 0;
    *TIMER_PERIODL = 0xc6bf;            
    *TIMER_PERIODH = 0x002d;
    *TIMER_STATUS = 0;             // rensa en gammal timeout
    *TIMER_CONTROL = 7;    
    enable_interrupt();
}
//MELVINWASHERE
int stoppa_timer(void) {
    *TIMER_CONTROL = 8;  
    *TIMER_STATUS = 0;     
    return tiondelar;
}//MELVINWASHERE
void tid_till_text(int tiondelar, char *ut) {
    if (tiondelar < 0) {
        tiondelar = 0;
    }
    if (tiondelar > 3599999) {
        tiondelar = 3599999;            
    }
    // 36000 tiondelar = 1 timme
    int min  = (tiondelar / 600) % 60;    // hela minuter, bara resten efter timmarna
    int sek  = (tiondelar / 10) % 60;
    ut[0] = '0' + min / 10; // tar resten 
    ut[1] = '0' + min % 10; // tar modulo 10 
    ut[2] = ':';
    ut[3] = '0' + sek / 10;
    ut[4] = '0' + sek % 10;
    ut[5] = 0;
}
//MELVINWASHERE
void rita_tid(int x, int y, int tiondelar, char färg) {
    char text[8];
    tid_till_text(tiondelar, text);
    skapa_låda(x, y, 42, 7, 0);
    rita_text(x, y, text, färg);
}
//MELVINWASHERE
void handle_interrupt(unsigned cause) {
  if (cause == 16) {                  // 16 = timern
        *TIMER_STATUS = 0;         // kvittera, annars avbryter den om och om igen
        tiondelar++;
        sekunder = 1;            // main ritar om tiden nästa varv
    }
}

////////////////////////////////////////
//       structs and emun             //
////////////////////////////////////////
/// Skapar en struct AABB för objekt med följande attributer
//TILDAHERE
typedef struct{
    int minX;
    int maxX;
    int minY;
    int maxY;
    int typ;//0 = skriver , 1= läser, 2 = trycker
    int bär; // -1 för kan inte bära på något. 
} AABB;

/// lägger till attributer till planerna //TILDAHERE
AABB Start = {138,182,170,190, 2, -1};
AABB x_knapp = {298,314,6,22, 2, -1};
AABB chek_knapp = {251,295,2,22,2,-1};
 
//knappar till de olika nivåerna //TILDAHERE
AABB nivå1 = {21,66,75,130,2, -1};
AABB nivå2 = {79,124,75,130,2, -1};
AABB nivå3 = {137,182,75,130,2, -1};
AABB nivå4 = {195,240,75,130,2, -1};
AABB nivå5 = {253,298,75,130,2, -1};
AABB nivå6 = {21,66,147,202,2, -1};
AABB nivå7 = {79,128, 147,202,2, -1};
AABB nivå8 = {137,182,147,202,2, -1};
AABB nivå9 = {195,240,147,202,2, -1};
AABB nivå10 = {253,298,147,202,2, -1};

/// här har vi kordinaterna till våra komponenter //TILDAHERE
AABB And = {0,40,195,235,1,0};
AABB Nand = {41,81,195,235,1,0};
AABB Or = {82,122,195,235,1,0};
AABB Xor = {123,163,195,235,1,0};
AABB Nor = {164,204,195,235,1,0};
AABB Not = {205,245,195,235,1,0};
AABB Splitter_1_4 = {246,286,195,235,1,0}; /// ide vi  kan ersätta bilden till andra splittern i samma kordinater
AABB Mux = {287,320,195,235,1,0};
AABB Inv_bit_split = {246,286,195,235,1,0}; 


//MELVINWASHERE
////////Tangentbord__________________________________________
AABB tangent_A = {20, 55, 90, 113, 2, -1};
AABB tangent_B = {60, 95, 90, 113, 2, -1};
AABB tangent_C = {100, 135, 90, 113, 2, -1};
AABB tangent_D = {140, 175, 90, 113, 2, -1};
AABB tangent_E = {180, 215, 90, 113, 2, -1};
AABB tangent_F = {220, 255, 90, 113, 2, -1};
AABB tangent_G = {260, 295, 90, 113, 2, -1};
AABB tangent_H = {20, 55, 118, 141, 2, -1};
AABB tangent_I = {60, 95, 118, 141, 2, -1};
AABB tangent_J = {100, 135, 118, 141, 2, -1};
AABB tangent_K = {140, 175, 118, 141, 2, -1};
AABB tangent_L = {180, 215, 118, 141, 2, -1};
AABB tangent_M = {220, 255, 118, 141, 2, -1};
AABB tangent_N = {260, 295, 118, 141, 2, -1};
AABB tangent_O = {20, 55, 146, 169, 2, -1};
AABB tangent_P = {60, 95, 146, 169, 2, -1};
AABB tangent_Q = {100, 135, 146, 169, 2, -1};
AABB tangent_R = {140, 175, 146, 169, 2, -1};
AABB tangent_S = {180, 215, 146, 169, 2, -1};
AABB tangent_T = {220, 255, 146, 169, 2, -1};
AABB tangent_U = {260, 295, 146, 169, 2, -1};
AABB tangent_V = {20, 55, 174, 197, 2, -1};
AABB tangent_W = {60, 95, 174, 197, 2, -1};
AABB tangent_X = {100, 135, 174, 197, 2, -1};
AABB tangent_Y = {140, 175, 174, 197, 2, -1};
AABB tangent_Z = {180, 215, 174, 197, 2, -1};
AABB tangent_DEL = {220, 255, 174, 197, 2, -1};
AABB tangent_OK = {260, 295, 174, 197, 2, -1};
//MELVINWASHERE
//håller kol på top 3 tider för nivå(x) //TILDAHERE
typedef struct{
    char namn1[9];
    char namn2[9];
    char namn3[9];
    int tid1;   /// i tiondelar
    int tid2;   /// i tiondelar 
    int tid3;  /// i tiondelar
}Namn_tid;

//håller kol på toptider i de olika nivåerna //TILDAHERE
Namn_tid nv1 = {"","","",0,0,0};
Namn_tid nv2 = {"","","",0,0,0};
Namn_tid nv3 = {"","","",0,0,0};
Namn_tid nv4 = {"","","",0,0,0};
Namn_tid nv5 = {"","","",0,0,0};
Namn_tid nv6 = {"","","",0,0,0};
Namn_tid nv7 = {"","","",0,0,0};
Namn_tid nv8 = {"","","",0,0,0};
Namn_tid nv9 = {"","","",0,0,0};
Namn_tid nv10 = {"","","",0,0,0};

//vilken Switch //TILDAHERE
typedef enum{ 
    MENY,VÄLJNIVÅ,QUITGAME,Nivå1,Nivå2,Nivå3,Nivå4,Nivå5,Nivå6,Nivå7,Nivå8,Nivå9,Nivå10,gameplay1,
    gameplay2,gameplay3,gameplay4,gameplay5,gameplay6,gameplay7,gameplay8,gameplay9,gameplay10,vunnit 
}STATES;

//TILDAHERE
/// hör skapar vi en klass för att kontrollera att alla gates som ska finnas med finns med i motsvarande gameplay
typedef struct{
    int gate1;
    int gate2;
    int gate3;
    int gate4;
    int gate5;
}Nivå_check;

//TILDAHERE
/// Här har vi en lista för att jämföra användarnas val av komponeneter med facit komponenter för att klara nivån. 
Nivå_check N1 = {-1,-1,-1,-1,-1};
Nivå_check F1 = {0,0,-1,-1,-1};

Nivå_check N2 = {-1,-1,-1,-1,-1};
Nivå_check F2 = {7,0,2,-1,-1};

Nivå_check N3 = {-1,-1,-1,-1,-1};
Nivå_check F3 = {2,3,-1,-1,-1, };

Nivå_check N4 = {-1,-1,-1,-1,-1};
Nivå_check F4 = {1,3,5,8,-1};

Nivå_check N5 = {-1,-1,-1,-1,-1};
Nivå_check F5 = {1,0,5,-1,-1};

Nivå_check N6 = {-1,-1,-1,-1,-1};
Nivå_check F6 = {4,3,-1,-1,-1};

Nivå_check N7 = {-1,-1,-1,-1,-1};
Nivå_check F7 = {6,0,-1,-1,-1};

Nivå_check N8 = {-1,-1,-1,-1,-1};
Nivå_check F8 = {6,0,3,-1,-1};

Nivå_check N9 = {-1,-1,-1,-1,-1};
Nivå_check F9 = {2,0,3,-1,-1};

Nivå_check N10 = {-1,-1,-1,-1,-1};
Nivå_check F10 = {7,5,3,0,6};
 //MELVINWASHERE //TILDAHERE
//En struktur i en struktur som håller koll på var alla komponenter i nivåerna är.
typedef struct{ 
    AABB ruta1;
    AABB ruta2;
    AABB ruta3;
    AABB ruta4;
    AABB ruta5;
}Tomma_rutor; 
//MELVINWASHERE
/// rutorna som ska klistras in till är alltid 0. håller kol på vilka rutor mållas upp. 
Tomma_rutor tommarutor_nv1 = {
    {104, 143, 32, 71, 0, -1}, 
    {208, 247, 52, 91, 0, -1},
    {-1, -1, -1, -1, 2, -1},
    {-1, -1, -1, -1, 2, -1},
    {-1, -1, -1, -1, 2, -1}
};

Tomma_rutor tommarutor_nv2 = {
    {96, 135, 70, 109, 0, -1},
    {160, 199, 42, 81, 0, -1},
    {160, 199, 100, 139, 0, -1},
    {-1, -1, -1, -1, 2, -1},
    {-1, -1, -1, -1, 2, -1}
};

Tomma_rutor tommarutor_nv3 = {
    {130, 169, 40, 79, 0, -1},
    {130, 169, 110, 149, 0, -1},
    {-1, -1, -1, -1, 2, -1},
    {-1, -1, -1, -1, 2, -1},
    {-1, -1, -1, -1, 2, -1}
};

Tomma_rutor tommarutor_nv4 = {
    {96, 135, 40, 79, 0, -1},
    {96, 135, 84, 123, 0, -1},
    {96, 135, 128, 167, 0, -1},
    {170, 209, 84, 123, 0, -1},
    {-1, -1, -1, -1, 2, -1}
};

Tomma_rutor tommarutor_nv5 = {
    {100, 139, 36, 75, 0, -1},
    {100, 139, 110, 149, 0, -1},
    {160, 199, 110, 149, 0, -1},
    {-1, -1, -1, -1, 2, -1},
    {-1, -1, -1, -1, 2, -1}
};

Tomma_rutor tommarutor_nv6 = {
    {96, 135, 40, 79, 0, -1},
    {176, 215, 80, 119, 0, -1},
    {-1, -1, -1, -1, 2, -1},
    {-1, -1, -1, -1, 2, -1},
    {-1, -1, -1, -1, 2, -1}
};

Tomma_rutor tommarutor_nv7 = {
    {110, 149, 50, 89, 0, -1},
    {190, 229, 110, 149, 0, -1},
    {-1, -1, -1, -1, 2, -1},
    {-1, -1, -1, -1, 2, -1},
    {-1, -1, -1, -1, 2, -1}
};

Tomma_rutor tommarutor_nv8 = {
    {140, 179, 50, 89, 0, -1},
    {84, 123, 130, 169, 0, -1},
    {190, 229, 100, 139, 0, -1},
    {-1, -1, -1, -1, 2, -1},
    {-1, -1, -1, -1, 2, -1}
};

Tomma_rutor tommarutor_nv9 = {
    {100, 139, 36, 75, 0, -1},
    {100, 139, 110, 149, 0, -1},
    {176, 215, 70, 109, 0, -1},
    {-1, -1, -1, -1, 2, -1},
    {-1, -1, -1, -1, 2, -1}
};

Tomma_rutor tommarutor_nv10 = {
    {78, 117, 90, 129, 0, -1},
    {140, 179, 34, 73, 0, -1},
    {140, 179, 80, 119, 0, -1},
    {140, 179, 126, 165, 0, -1},
    {204, 243, 84, 123, 0, -1}
};

//klassen som skappar musen(sakan som rör sig på skärmen men hjälp av tangenterna som vi valt)//TILDAHERE
typedef struct{
    int minX;
    int maxX;
    int minY;
    int maxY;
    char färg; //färgen musen har
    int bär_på;//vad den bär på, 99 om ingenting
} MUS;
//musobjektet  //TILDAHERE
MUS musobjekt = {
    120, ///minsta x 
    125, ///hösta x 
    170, ///minsta y 
    175, ///högsta y 
    28, // Musens färg från början
    99
};

///////////////////////////////////////
//         Funktioner och annat      //
///////////////////////////////////////

//mållar ut musen//MELVINWASHERE
void mus(MUS *m){
    skapa_låda(musobjekt.minX,musobjekt.minY, 5, 5, musobjekt.färg);
}

//kollar om musen och en "knapp" har gemensamma pixlar på skärmen, det vill säga är på varandra //TILDAHERE
int check(AABB a ,MUS b){
    if(a.maxX<b.minX||a.minX>b.maxX){
        return 0;}
    if(a.maxY<b.minY||a.minY>b.maxY){
        return 0;}
    int output = 1;
    return output;
}

//Kollar om man trycker på tangentbordet i state = vunnit //MELVINWASHERE
int läsa_tangent(void) {
    if (check(tangent_A, musobjekt)) { return 0; }
    if (check(tangent_B, musobjekt)) { return 1; }
    if (check(tangent_C, musobjekt)) { return 2; }
    if (check(tangent_D, musobjekt)) { return 3; }
    if (check(tangent_E, musobjekt)) { return 4; }
    if (check(tangent_F, musobjekt)) { return 5; }
    if (check(tangent_G, musobjekt)) { return 6; }
    if (check(tangent_H, musobjekt)) { return 7; }
    if (check(tangent_I, musobjekt)) { return 8; }
    if (check(tangent_J, musobjekt)) { return 9; }
    if (check(tangent_K, musobjekt)) { return 10; }
    if (check(tangent_L, musobjekt)) { return 11; }
    if (check(tangent_M, musobjekt)) { return 12; }
    if (check(tangent_N, musobjekt)) { return 13; }
    if (check(tangent_O, musobjekt)) { return 14; }
    if (check(tangent_P, musobjekt)) { return 15; }
    if (check(tangent_Q, musobjekt)) { return 16; }
    if (check(tangent_R, musobjekt)) { return 17; }
    if (check(tangent_S, musobjekt)) { return 18; }
    if (check(tangent_T, musobjekt)) { return 19; }
    if (check(tangent_U, musobjekt)) { return 20; }
    if (check(tangent_V, musobjekt)) { return 21; }
    if (check(tangent_W, musobjekt)) { return 22; }
    if (check(tangent_X, musobjekt)) { return 23; }
    if (check(tangent_Y, musobjekt)) { return 24; }
    if (check(tangent_Z, musobjekt)) { return 25; }
    if (check(tangent_DEL, musobjekt)) { return 26; }
    if (check(tangent_OK, musobjekt)) { return 27; }
    return -1;
}
/// Logiken som finns baken tangenten som lägger till bokstäver om knappen och musen är på varandra.  //MELVINWASHERE
int skriv_namn(char *namn) {
    int tangent = läsa_tangent();
    print_dec(tangent);
    if (tangent == -1) { 
        return 0;
     }         
    int längd = 0;                     
    while (namn[längd] != 0) { längd++; }

    if (tangent < 26) {                       
        if (längd < 8){               
            namn[längd] = 'A' + tangent;  /// konverterar int till sträng
            namn[längd + 1] = 0;
          }}
        
    else if (tangent == 26) {              
        if (längd > 0){ 
            namn[längd - 1] = 0; }
         } 
    else {                            
        return 1;
              }
    return 0;
            }

//Väljer rätt bild/komponent att ta upp //MELVINWASHERE //TILDAHERE
int rätt_bild(int bild_kod){ 
    int adress;
    if(bild_kod == 0){ adress = &and_sprite[0][0]; return adress;}
    if(bild_kod == 1){ adress = &nand_sprite[0][0]; return adress;}
    if(bild_kod == 2){ adress = &or_sprite[0][0]; return adress;}
    if(bild_kod == 3){ adress = &xor_sprite[0][0]; return adress;}
    if(bild_kod == 4){ adress = &nor_sprite[0][0]; return adress;}
    if(bild_kod == 5){ adress = &not_sprite[0][0]; return adress;}
    if(bild_kod == 6){ adress = &mux_sprite[0][0]; return adress;}
    if(bild_kod == 7){ adress = &splitter_1to4_sprite[0][0]; return adress;}
    if(bild_kod == 8){ adress = &combiner_4to1_sprite[0][0]; return adress;}
}

//Lägger in i Nivå_check. Dessa gämmför man sen med facit för att kolla om de har rätt.//MELVINWASHERE //TILDAHERE
void klistra_in_komponent(Tomma_rutor*t,Nivå_check *N){
    if(musobjekt.bär_på == 99){
        return;}
    if (t->ruta1.typ == 0 && check(t->ruta1, musobjekt)) 
        {N->gate1 = musobjekt.bär_på;}    
    if (t->ruta2.typ == 0 && check(t->ruta2, musobjekt)) 
        {N->gate2 = musobjekt.bär_på;}
    if (t->ruta3.typ == 0 && check(t->ruta3, musobjekt)) 
        {N->gate3 = musobjekt.bär_på;}      
    if (t->ruta4.typ == 0 && check(t->ruta4, musobjekt)) 
        {N->gate4 = musobjekt.bär_på;}
    if (t->ruta5.typ == 0 && check(t->ruta5, musobjekt)) 
        {N->gate5 = musobjekt.bär_på;}
}

//Ritar in bilder där komponenter siter //TILDAHERE
void rita_kompenter(Tomma_rutor*t,Nivå_check*N){
if(N->gate1 != -1){
    rita_bild(t->ruta1.minX,t->ruta1.minY,40,40,rätt_bild(N->gate1));}
else if(t->ruta1.minX != -1){skapa_låda(t->ruta1.minX,t->ruta1.minY,40,40,0xFF);}
if(N->gate2 != -1){
    rita_bild(t->ruta2.minX,t->ruta2.minY,40,40,rätt_bild(N->gate2));}
else if(t->ruta2.minX != -1){skapa_låda(t->ruta2.minX,t->ruta2.minY,40,40,0xFF);}
if(N->gate3 != -1){
    rita_bild(t->ruta3.minX,t->ruta3.minY,40,40,rätt_bild(N->gate3));}
else if(t->ruta3.minX != -1){skapa_låda(t->ruta3.minX, t->ruta3.minY, 40, 40, 0xFF);
}
if(N->gate4 != -1){
    rita_bild(t->ruta4.minX,t->ruta4.minY,40,40,rätt_bild(N->gate4));}
else if(t->ruta4.minX != -1){skapa_låda(t->ruta4.minX, t->ruta4.minY, 40, 40, 0xFF);
}
if(N->gate5 != -1){
    rita_bild(t->ruta5.minX,t->ruta5.minY,40,40,rätt_bild(N->gate5));}
else if(t->ruta5.minX != -1){skapa_låda(t->ruta5.minX, t->ruta5.minY, 40, 40, 0xFF);
}
}

#define klickafärg 0xff//MELVINWASHERE

//Kollar vilken komponent musen tar upp för alla nivåer utom nivå 4. //TILDAHERE
void knapptryck_game(void){ 
    if(check(And,musobjekt) == 1){musobjekt.bär_på = 0;musobjekt.färg = klickafärg; return;}
    if(check(Nand,musobjekt) == 1){musobjekt.bär_på = 1;musobjekt.färg = klickafärg; return;}
    if(check(Or,musobjekt) == 1){musobjekt.bär_på = 2;musobjekt.färg = klickafärg; return;}
    if(check(Nor,musobjekt)){musobjekt.bär_på = 3;musobjekt.färg = klickafärg; return;}
    if(check(Xor,musobjekt)){musobjekt.bär_på = 4;musobjekt.färg = klickafärg; return;}
    if(check(Not,musobjekt)){musobjekt.bär_på = 5;musobjekt.färg = klickafärg; return;}
    if(check(Mux,musobjekt)){musobjekt.bär_på = 6;musobjekt.färg = klickafärg; return;} 
    if(check(Splitter_1_4,musobjekt)){musobjekt.bär_på = 7;musobjekt.färg = klickafärg; return;}
    return;
}

/// Denna funktion använder vi för att ersätta kordinaterna för splitter 1 till 4 med splitter 4 till 1  //TILDAHERE 
void knapptryck_game4(void){
    if(check(And,musobjekt) == 1){musobjekt.bär_på = 0;musobjekt.färg = 45; return;}
    if(check(Nand,musobjekt) == 1){musobjekt.bär_på = 1;musobjekt.färg = klickafärg; return;}
    if(check(Or,musobjekt) == 1){musobjekt.bär_på = 2;musobjekt.färg = klickafärg; return;}
    if(check(Nor,musobjekt)){musobjekt.bär_på = 3;musobjekt.färg = klickafärg; return;}
    if(check(Xor,musobjekt)){musobjekt.bär_på = 4;musobjekt.färg = klickafärg; return;}
    if(check(Not,musobjekt)){musobjekt.bär_på = 5;musobjekt.färg = klickafärg; return;}
    if(check(Mux,musobjekt)){musobjekt.bär_på = 6;musobjekt.färg = klickafärg; return;}
    if(check(Inv_bit_split,musobjekt)){musobjekt.bär_på = 8;musobjekt.färg = klickafärg; return;} 
    return;
}

//Kollar vilken knapp man tryckt på och flytar mussen därefter //TILDAHERE
int reload_mus(MUS *m, int* buttons, int* reload, int glo_niv_chek){
    if (*buttons == RIGHT){
        musobjekt.minX = musobjekt.minX + 5;
        musobjekt.maxX = musobjekt.maxX + 5;
        *reload = 1; 
        return 0;
    }
    if (*buttons == UPP){
        musobjekt.minY = musobjekt.minY - 5;
        musobjekt.maxY = musobjekt.maxY - 5;
        *reload = 1; 
        return 0;
    }
    if (*buttons == DOWN){
        musobjekt.minY = musobjekt.minY + 5;
        musobjekt.maxY = musobjekt.maxY + 5;
        *reload = 1; 
        return 0;
    }   
    if (*buttons == LEFT){
        musobjekt.minX = musobjekt.minX - 5;
        musobjekt.maxX = musobjekt.maxX - 5;
        *reload = 1; 
        return 0;
    }
     
    if (*buttons == ENTER){
        if(glo_niv_chek == 4){
            knapptryck_game4();}
        else{
            knapptryck_game();}
        musobjekt.färg = 45;
        *reload = 1;
        return 0 ;    
    }

    *reload = 0;
    return 0;
}

//skriver ut tid och namn på nivåerna//MELVINWASHERE  //TILDAHERE
void skriv_score(Namn_tid * S){  
rita_text(108,44, "1",0xFC);
rita_text(108,70,"2",0xFC); 
rita_text(108,96,"3",0xFC);  
char ut[6];
    if(S->tid1 != 0){

    tid_till_text(S->tid1,ut);
    
    rita_text(122,44,S->namn1, 0xFC);
    rita_text(225, 44, ut, 0xFC);
    }

    if(S->tid2 != 0){ 
    tid_till_text(S->tid2,ut);    
       
    rita_text(122,70,S->namn2, 0xFC);
    rita_text(225,70,ut,0xFC);}

    if(S->tid3 != 0){ 
    tid_till_text(S->tid3,ut);  

    rita_text(122,96,S->namn3,0xFC);
    rita_text(225, 96,ut,0xFC);
    } 
}


int pressed;          // knappar som precis trycktes ner (bara en gång per tryck)
int old_buttons;
//MELVINWASHERE
/// reloadKnappar med buttons
void reload_knappar(int* buttons){
    *GPIO_DIR &= ~0x1F; /// sätter rätt settings
    *buttons = *GPIO_DATA & 0x1F;
    pressed = *buttons &~ old_buttons; 
    old_buttons = *buttons;
}
//MELVINWASHERE
//TILDAHERE
/// Denna funktion ska jämföra vilka komponenter som ska vara valda och kontrollerar att outputen är korrekt
int rätta_nivå(Nivå_check N, Nivå_check F){ 
if (N.gate1 == F.gate1 && N.gate2 == F.gate2 && N.gate3 == F.gate3 && N.gate4 == F.gate4 && N.gate5 == F.gate5)
{return 1;}
return 0;
}

//Kollar vilken nivå man väljer från state = VÄLäNIVÅ. //TILDAHERE
int nivåval(){
    if(check(nivå1, musobjekt)){
        return 1;}
    else if (check(nivå2, musobjekt)){
        return 2;}
    else if (check(nivå3, musobjekt)){
        return 3;}
    else if (check(nivå4, musobjekt)){
        return 4;}
    else if (check(nivå5, musobjekt)){
        return 5;}
    else if (check(nivå6, musobjekt)){
        return 6;}
    else if (check(nivå7, musobjekt)){
        return 7;}
    else if (check(nivå8, musobjekt)){
        return 8;}
    else if (check(nivå9, musobjekt)){
        return 9;}
    else if (check(nivå10, musobjekt)){
        return 10;}
    else{
        return 0;}
}

//Kollar om man lagt rätt gate på rätt plats. //TILDAHERE
int check_facit(Nivå_check *n, Nivå_check *f){ 
if(n -> gate1 != f -> gate1){
    return 0;}
if(n -> gate2 != f -> gate2){
    return 0;}
if(n -> gate3 != f -> gate3){
    return 0;}
if(n -> gate4 != f -> gate4){
    return 0;}
if(n -> gate5 != f -> gate5){
    return 0;}
return 1;}

//Gör så att när användaren går in på nivån igen så måste dem göra om nivån från början. //TILDAHERE
void nollställ(Nivå_check *N){
    N->gate1 = -1;
    N->gate2 = -1;
    N->gate3 = -1;
    N->gate4 = -1;
    N->gate5 = -1;
}
//MELVINWASHERE
//Ser till att (nya)namn sparas
char namn_str[9] = "";
//MELVINWASHERE
//ser till att namn koppieras och sparas på nytt
void kopierar_attributnamn(char *till, char *från){
    int i = 0; 
    while(från[i]!= 0 && i < 8){ 
        till[i] = från[i];
        i++;
    }
    till[i]=0; 
 }
//MELVINWASHERE
//Lägger in och sparar data på rätt plats(Namn_tid,struct)  //TILDAHERE
void sparaData(Namn_tid * N, int tiondelar, char *nyttnamn ){
    char namn1[9];   //spara våra namn från structures Namn och tid 
    char namn2[9]; 
    char namn3[9];
    int tid1 = N->tid1; /// sparar alla tiondelar
    int tid2 = N->tid2;
    int tid3 = N->tid3;
    kopierar_attributnamn(namn1,N->namn1); //// Den här kopierar atributer fårn Namn_tid 
    kopierar_attributnamn(namn2,N->namn2);
    kopierar_attributnamn(namn3,N->namn3);

    if(tid1 == 0 ){tid1 = 9999999;}
    if(tid2 == 0 ){tid2 = 9999999;}
    if(tid3 == 0 ){tid3 = 9999999;}
    
    if(tiondelar < tid1){ 
    
        kopierar_attributnamn(namn3,namn2);
        tid3 = tid2;
        kopierar_attributnamn(namn2,namn1);
        tid2 = tid1;
        kopierar_attributnamn(namn1,nyttnamn);
        tid1 = tiondelar;}
    
    else if(tiondelar < tid2){
        
        kopierar_attributnamn(namn3,namn2); 
        tid3 = tid2;
        kopierar_attributnamn(namn2,nyttnamn);
        tid2 = tiondelar;}
    
    else if(tiondelar < tid3){
        kopierar_attributnamn(namn3, nyttnamn); 
        tid3 = tiondelar;}

    if (tid1 == 9999999 ){tid1 = 0;namn1[0]= 0;}
    if (tid2 == 9999999 ){tid2 = 0;namn2[0]= 0;}
    if (tid3 == 9999999 ){tid3 = 0;namn3[0]= 0;}
    
    kopierar_attributnamn(N->namn1, namn1); 
    N->tid1 = tid1;
    kopierar_attributnamn(N->namn2, namn2); 
    N->tid2 = tid2;
    kopierar_attributnamn(N->namn3, namn3); 
    N->tid3 = tid3;
    }

 //MELVINWASHERE  //TILDAHERE
/// -----------------------------------------------------------
// MAIN: allt körs från denna funktion. Använder switch för att gå mellan sidorna.
int main(){
    int buttons = -1;      // knappar som hålls ner just nu
    
    int reload = 1; 
    *GPIO_DIR &= ~0x1F; /// sätter rätt settings
    Dubbel_buff();   // NY: visa bild A, rita i bild B
    int glo_niv_chek = 0;
    STATES state = MENY; ////ändra  till MENY sen 
    
    while(1){  
        //används för att gå mellan sidorna
        switch(state){
            
            case MENY:
                if(reload){
                    clearScreen(0);
                    rita_spelmeny();
                    mus(&musobjekt); // ritar musen 
                    swap_buffers();   // NY: visa den färdiga bilden
                    reload = 0; 
                    }
                reload_knappar(&buttons); //tar input från knapparna
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
                if(buttons == ENTER && check(Start,musobjekt) == 1){
                    state = VÄLJNIVÅ; 
                    delay(5000);
                    }  
                //if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                //    state = QUITGAME;
                  //  }  
                      
                break;   
            
                    
            case VÄLJNIVÅ:
                if (reload){
                    clearScreen(0);
                    rita_bild(0,0,320,240, &niva_bild[0][0]);
                    print("VÄLJNIVÅ"); 
                    rita_x_knapp(298, 6);
                    mus(&musobjekt); // ritar musen 
                    swap_buffers();   // NY: visa den färdiga bilden
                    reload = 0;
                    }
                reload_knappar(&buttons); //tar input från knapparna
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                state = MENY;
                    }
                if(buttons == ENTER && nivåval()!=0){
                    state = 2+nivåval();
                    delay(5000);
                    }
                break;
                
          /// här har vi våra nivårer ----------------------------------------         
          
            case Nivå1:
                if (reload){
                    nollställ(&N1);
                    clearScreen(0);
                    rita_x_knapp(298, 6);
                    rita_play();
                    rita_namn_tid();
                    mus(&musobjekt); // ritar musen 
                    skriv_score(&nv1); 
                    swap_buffers();   // NY: visa den färdiga bilden
                    reload = 0;
                    }
                reload_knappar(&buttons); //tar input från knapparna
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){ //
                    state = VÄLJNIVÅ;
                    delay(5000);               }
                if(buttons == ENTER && check(Start,musobjekt) == 1){ /////// PLAY 
                    state = gameplay1;
                    glo_niv_chek = 1;
                    starta_timer();
                    delay(5000);
               }
                break;

            case Nivå2:
                if (reload){
                    nollställ(&N2);
                    clearScreen(0);
                    rita_x_knapp(298, 6);
                    rita_play();
                    rita_namn_tid();
                    mus(&musobjekt); // ritar musen 
                    skriv_score(&nv2); 
                    swap_buffers();   // NY: visa den färdiga bilden
                    reload = 0;
           
                    }
                reload_knappar(&buttons); //tar input från knapparna
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                    state = VÄLJNIVÅ;
                    delay(5000);
                  }
                if(buttons == ENTER && check(Start,musobjekt) == 1){
                    state = gameplay2;
                    glo_niv_chek = 2;
                    starta_timer();
                    delay(5000); 
                }
                break;

            case Nivå3:
                if (reload){
                    nollställ(&N3);
                    clearScreen(0);
                    rita_x_knapp(298, 6);
                    rita_play();
                    rita_namn_tid();
                    mus(&musobjekt);// ritar musen 
                    skriv_score(&nv3); 
                    swap_buffers();   // NY: visa den färdiga bilden
                    reload = 0;
      
                    }
                    reload_knappar(&buttons); //tar input från knapparna
                    reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                    state = VÄLJNIVÅ;
                    delay(5000);
                   }
                if(buttons == ENTER && check(Start,musobjekt) == 1){
                    state = gameplay3;
                    glo_niv_chek = 3;
                    starta_timer();
                    delay(5000);
                }
                break;
                
            case Nivå4:
                if (reload){
                    nollställ(&N4);
                    clearScreen(0);
                    rita_x_knapp(298, 6);
                    rita_play();
                    rita_namn_tid();
                    mus(&musobjekt); // ritar musen 
                    skriv_score(&nv4); 
                    swap_buffers();   // NY: visa den färdiga bilden
                    reload = 0;
                 
                    }
                reload_knappar(&buttons); //tar input från knapparna
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                    state = VÄLJNIVÅ;
                    delay(5000);
                }
                if(buttons == ENTER && check(Start,musobjekt) == 1){
                    state = gameplay4;
                    glo_niv_chek = 4;
                    starta_timer();
                    delay(5000);
                }
                    break;

            case Nivå5:
                if (reload){
                    nollställ(&N5);
                    clearScreen(0);
                    rita_x_knapp(298, 6);
                    rita_play();
                    rita_namn_tid();
                    mus(&musobjekt);// ritar musen 
                    skriv_score(&nv5); 
                    swap_buffers();   // NY: visa den färdiga bilden
                    reload = 0;
                 
                    }
                reload_knappar(&buttons); //tar input från knapparna
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                    state = VÄLJNIVÅ;
                    delay(5000);
                }
                if(buttons == ENTER && check(Start,musobjekt) == 1){
                    state = gameplay5;
                    glo_niv_chek = 5;
                    starta_timer();
                    delay(5000);    
                }
                break;
            case Nivå6:
                if (reload){
                    nollställ(&N6);
                    clearScreen(0);
                    rita_x_knapp(298, 6);
                    rita_play();
                    rita_namn_tid();
                    mus(&musobjekt); // ritar musen 
                    skriv_score(&nv6); 
                    swap_buffers();   // NY: visa den färdiga bilden
                    reload = 0;
                 
                    }
                reload_knappar(&buttons); //tar input från knapparna
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                    state = VÄLJNIVÅ;
                    delay(5000);
                }
                if(buttons == ENTER && check(Start,musobjekt) == 1){
                    state = gameplay6;
                    glo_niv_chek = 6;
                    starta_timer();
                    delay(5000);
                }
                break; 

            case Nivå7:
                if (reload){
                    nollställ(&N7);
                    clearScreen(0);
                    rita_x_knapp(298, 6);
                    rita_play();
                    rita_namn_tid();
                    mus(&musobjekt); // ritar musen 
                    skriv_score(&nv7); 
                    swap_buffers();   // NY: visa den färdiga bilden
                    reload = 0;
                 
                    }
                reload_knappar(&buttons); //tar input från knapparna
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                    state = VÄLJNIVÅ;
                    delay(5000);
            
                }
                if(buttons == ENTER && check(Start,musobjekt) == 1){
                    state = gameplay7;
                    glo_niv_chek = 7;
                    starta_timer();
                    delay(5000);
    
                }
                break; 

            case Nivå8:
                if (reload){
                    nollställ(&N8);
                    clearScreen(0);
                    rita_x_knapp(298, 6);
                    rita_play();
                    rita_namn_tid();
                    mus(&musobjekt);// ritar musen 
                    skriv_score(&nv8); 
                    swap_buffers();   // NY: visa den färdiga bilden
                    reload = 0;
                 
                    }
                reload_knappar(&buttons); //tar input från knapparna
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                    state = VÄLJNIVÅ;
                    delay(5000);
                    //  switch(MENY);
                }
                if(buttons == ENTER && check(Start,musobjekt) == 1){
                    state = gameplay8;
                    glo_niv_chek = 8;
                    starta_timer();
                    delay(5000);
                    //  switch(MENY);
                }         
                break;  

            case Nivå9:
                if (reload){
                    nollställ(&N9);
                    clearScreen(0);
                    rita_x_knapp(298, 6);
                    rita_play();
                    rita_namn_tid();
                    mus(&musobjekt); // ritar musen 
                    skriv_score(&nv9); 
                    swap_buffers();   // NY: visa den färdiga bilden
                    reload = 0;
                 
                    }
                reload_knappar(&buttons); //tar input från knapparna
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                    state = VÄLJNIVÅ;
                    delay(5000);
                }
                if(buttons == ENTER && check(Start,musobjekt) == 1){
                    state = gameplay9;
                    glo_niv_chek = 9;
                    starta_timer();
                    delay(5000);
          
                }
                break;  

            case Nivå10:
                if (reload){
                    nollställ(&N10);
                    clearScreen(0);
                    rita_x_knapp(298, 6);
                    rita_play();
                    rita_namn_tid();
                    mus(&musobjekt);  // ritar musen 
                    skriv_score(&nv10); 
                    swap_buffers(); // NY: visa den färdiga bilden
                    reload = 0;
                 
                    }
                reload_knappar(&buttons); //tar input från knapparna
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                    state = VÄLJNIVÅ;
                    delay(5000);
                }
                if(buttons == ENTER && check(Start,musobjekt) == 1){
                    state = gameplay10;
                    glo_niv_chek = 10;
                    starta_timer();
                    delay(5000);
                }
                break;  

            /// Här har vi våra gameplays_____________________________________________________
            case gameplay1:
                if (reload){
                    clearScreen(0);
                    rita_x_knapp(298, 6);        
                    gameplay1_rita();
                    rita_check();

                    if(buttons == ENTER){
                    klistra_in_komponent(&tommarutor_nv1,&N1);}

                    rita_kompenter(&tommarutor_nv1,&N1);  
                    mus(&musobjekt); // ritar musen 
                    swap_buffers();   // visa den färdiga bilden
                    reload = 0;
                    }
           
                    delay(1000);
                    reload_knappar(&buttons);
               
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);

                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                        state = Nivå1;
                        delay(5000);
                    }
               if(buttons == ENTER && check(chek_knapp,musobjekt) == 1){
                    if(check_facit(&N1,&F1) == 1){
                        tiondelar = stoppa_timer();
                        state = vunnit;
                        glo_niv_chek = 1;
                         }}
                
                break;
            case gameplay2:
                 if (reload){
                    clearScreen(0);
                    rita_x_knapp(298, 6);        
                    gameplay2_rita(); 
                    rita_check();

                    if(buttons == ENTER){
                    klistra_in_komponent(&tommarutor_nv2,&N2);}
                    rita_kompenter(&tommarutor_nv2,&N2);  
                    mus(&musobjekt);// ritar musen 
                    swap_buffers(); // visa den färdiga bilden
                    reload = 0;
                    }
                    delay(1000);
                    reload_knappar(&buttons);
                    reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);

                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                        state = Nivå2;
                        delay(5000);
                    }
                if(buttons == ENTER && check(chek_knapp,musobjekt) == 1){
                    if(check_facit(&N2,&F2)== 1){
                        state = vunnit;
                        tiondelar = stoppa_timer();
                        glo_niv_chek = 2;
                     }
                }
                
                
                break;
            case gameplay3:
                 if (reload){
                    clearScreen(0);
                    rita_x_knapp(298, 6);        
                    gameplay3_rita();
                    rita_check();

                    if(buttons == ENTER){
                    klistra_in_komponent(&tommarutor_nv3,&N3);}
                    rita_kompenter(&tommarutor_nv3,&N3);  
                    mus(&musobjekt); // ritar musen 
                    swap_buffers();   // visa den färdiga bilden
                    reload = 0;
                    }
                delay(1000);
                reload_knappar(&buttons);               
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);

                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                        state = Nivå3;
                        delay(5000);
                    }
                if(buttons == ENTER && check(chek_knapp,musobjekt) == 1){
                    if(check_facit(&N3,&F3)== 1){
                        state = vunnit;
                        tiondelar = stoppa_timer();
                   
                        glo_niv_chek = 3;
                                }}
            
                break;
            case gameplay4:
                if (reload){
                    clearScreen(0);
                    rita_x_knapp(298, 6);        
                    gameplay4_rita();
                    rita_check();

                    if(buttons == ENTER){
                    klistra_in_komponent(&tommarutor_nv4,&N4);}

                    rita_kompenter(&tommarutor_nv4,&N4);  
                    mus(&musobjekt); // ritar musen 
                    swap_buffers(); // visa den färdiga bilden
                    reload = 0;
                    }
                delay(1000);
                reload_knappar(&buttons);
               
                reload_mus(&musobjekt, &buttons, &reload, glo_niv_chek);

                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                        state = Nivå4;
                        delay(5000);
                        }
                if(buttons == ENTER && check(chek_knapp,musobjekt) == 1){
                    if(check_facit(&N4,&F4)== 1){
                        state = vunnit;
                        tiondelar = stoppa_timer();
                        glo_niv_chek = 4;
                    }}
               
                break;
            case gameplay5:
                if (reload){
                    clearScreen(0);
                    rita_x_knapp(298, 6);        
                    gameplay5_rita();
                    rita_check();

                    if(buttons == ENTER){
                    klistra_in_komponent(&tommarutor_nv5,&N5);}

                    rita_kompenter(&tommarutor_nv5,&N5);  
                    mus(&musobjekt); // ritar musen 
                    swap_buffers(); // visa den färdiga bilden
                    reload = 0;
                    }
                delay(1000);
                reload_knappar(&buttons);
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);

                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                        state = Nivå5;
                        delay(5000);
                        }
                if(buttons == ENTER && check(chek_knapp,musobjekt) == 1){
                    if(check_facit(&N5,&F5)== 1){
                        state = vunnit;
                        tiondelar = stoppa_timer();
                        glo_niv_chek = 5;
                    }               }
                
                break;
            case gameplay6:
                 if (reload){
                    clearScreen(0);
                    rita_x_knapp(298, 6);        
                    gameplay6_rita();
                    rita_check();

                    if(buttons == ENTER){
                    klistra_in_komponent(&tommarutor_nv6,&N6);}

                    rita_kompenter(&tommarutor_nv6,&N6);  
                    mus(&musobjekt);// ritar musen 
                    swap_buffers();// visa den färdiga bilden
                    reload = 0;
                    }
     
                delay(1000);
                reload_knappar(&buttons);
               
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);

                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                        state = Nivå6;
                        delay(5000);
                    }
                if(buttons == ENTER && check(chek_knapp,musobjekt) == 1){
                    if(check_facit(&N6,&F6) == 1){
                        state = vunnit;
                        tiondelar = stoppa_timer();
                        glo_niv_chek = 6;
                    }               } 
                
                break;
            case gameplay7:
                if (reload){
                    clearScreen(0); 
                    rita_x_knapp(298, 6);        
                    gameplay7_rita();
                    rita_check();

                    if(buttons == ENTER){
                    klistra_in_komponent(&tommarutor_nv7,&N7);}

                    rita_kompenter(&tommarutor_nv7,&N7);  
                    mus(&musobjekt); // ritar musen 
                    swap_buffers();   // visa den färdiga bilden
                    reload = 0;
                    }
            

                delay(1000);
                reload_knappar(&buttons);
               
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);

                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                        state = Nivå7;
                        delay(5000);
                   }
                if(buttons == ENTER && check(chek_knapp,musobjekt) == 1){
                    if(check_facit(&N7,&F7) == 1){
                        state = vunnit;
                        tiondelar = stoppa_timer();
                        glo_niv_chek = 7;
                        }}
                
                break;
            case gameplay8:
                if (reload){
                    clearScreen(0);
                    rita_x_knapp(298, 6);        
                    gameplay8_rita();
                    rita_check();

                    if(buttons == ENTER){
                    klistra_in_komponent(&tommarutor_nv8,&N8);}
                    rita_kompenter(&tommarutor_nv8,&N8);  
                    mus(&musobjekt); // ritar musen 
                    swap_buffers();   // visa den färdiga bilden
                    reload = 0;
                    }
                
         
                delay(1000);
                reload_knappar(&buttons);
               
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);

                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                        state = Nivå1;
                        delay(5000);
                    }
                if(buttons == ENTER && check(chek_knapp,musobjekt) == 1){
                    if(check_facit(&N8,&F8) == 1){
                        state = vunnit;
                        glo_niv_chek = 8;
                        tiondelar = stoppa_timer();
                }}
                
                break;
            case gameplay9:
                if (reload){
                    clearScreen(0);
                 
                    rita_x_knapp(298, 6);        
                    gameplay9_rita();
                    rita_check();

                    if(buttons == ENTER){
                    klistra_in_komponent(&tommarutor_nv9,&N9);}
                    rita_kompenter(&tommarutor_nv9,&N9);  
                    mus(&musobjekt);  // ritar musen 
                    swap_buffers();   // visa den färdiga bilden
                    reload = 0;
            
                    }

                delay(1000);
                reload_knappar(&buttons);
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);

                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                        state = Nivå9;
                        delay(5000);
                      }
                if(buttons == ENTER && check(chek_knapp,musobjekt)){
                      if(check_facit(&N9,&F9) == 1){
                        state = vunnit;
                        tiondelar = stoppa_timer();
                        glo_niv_chek = 9;
                               }               }
                
                break;
            case gameplay10:
                if (reload){
                    clearScreen(0);
                    rita_x_knapp(298, 6);        
                    gameplay10_rita();
                    rita_check();

                    if(buttons == ENTER){
                    klistra_in_komponent(&tommarutor_nv10,&N10);
                }
                    rita_kompenter(&tommarutor_nv10,&N10);  
                    mus(&musobjekt); // ritar musen 
                    swap_buffers();  // visa den färdiga bilden
                    reload = 0;
                    }
                delay(1000);
                reload_knappar(&buttons);
               
                reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);

                if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                        state = Nivå10;
                        delay(5000);
      
                        }

                    if(buttons == ENTER && check(chek_knapp,musobjekt) == 1){
                    if(check_facit(&N10,&F10) == 1){
                        state = vunnit;
                        tiondelar = stoppa_timer();
                        glo_niv_chek = 10;
                    }}
                
                break;



            //// Här vill vi hamna när vi har klarat nivån och får nu skriva namn    
            case vunnit:
            if (reload){
                clearScreen(0); 
                rita_x_knapp(298, 6);
                rita_bild(20,90,276,108,&tangentbord_bild[0][0]);
                mus(&musobjekt); // ritar musen 
                rita_text(120,40,namn_str,0xFF); /// behöver vi en sträng.  prio 1
                swap_buffers();  // NY: visa den färdiga bilden
                reload = 0; 
                }
            delay(3000);
            reload_knappar(&buttons);
            reload_mus(&musobjekt, &buttons, &reload,glo_niv_chek);
            
            if(pressed == ENTER){
                if (skriv_namn(namn_str)==1){ 
                    if(glo_niv_chek == 1){          
                        sparaData(&nv1,tiondelar, namn_str); namn_str[0]= 0;}
                    if(glo_niv_chek == 2){
                        sparaData(&nv2,tiondelar, namn_str); namn_str[0]= 0;}
                    if(glo_niv_chek == 3){
                        sparaData(&nv3,tiondelar, namn_str); namn_str[0]= 0;}
                    if(glo_niv_chek == 4){
                        sparaData(&nv4,tiondelar, namn_str); namn_str[0]= 0;}
                    if(glo_niv_chek == 5){
                        sparaData(&nv5,tiondelar, namn_str); namn_str[0]= 0;}
                    if(glo_niv_chek == 6){
                        sparaData(&nv6,tiondelar, namn_str); namn_str[0]= 0;}
                    if(glo_niv_chek == 7){
                        sparaData(&nv7,tiondelar, namn_str); namn_str[0]= 0;}
                    if(glo_niv_chek == 8){
                        sparaData(&nv8,tiondelar, namn_str); namn_str[0]= 0;}
                    if(glo_niv_chek == 9){
                        sparaData(&nv9,tiondelar, namn_str); namn_str[0]= 0;}
                    if(glo_niv_chek == 10){
                        sparaData(&nv10,tiondelar, namn_str); namn_str[0]= 0;}
                    state = glo_niv_chek + 2; 
                    }
                }
            if(buttons == ENTER && check(x_knapp,musobjekt) == 1){
                state = 2+glo_niv_chek;
                delay(5000);
            }
    
            break;
             /// Här hamnar vi om vi stänger av programmet   
            case QUITGAME: 
                clearScreen(0);
                        // NY: visa den färdiga bilden
              
                print("QUIT"); 
                return 0;
                break;
                   
                }
            }
             ///varning_måste vara utanför WHILE(1)
    }
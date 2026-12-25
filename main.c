#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
    unsigned char karakter;
    int frekans;
    char kod[256];
}KarakterBilgisi;

KarakterBilgisi bilgi;
KarakterBilgisi bilgiler[256]={0};
char kod[256];
char metin[1000];
unsigned char sıkıstırılmıs[32000];
int baytSayisi;
unsigned char bayt;
int toplamBitSayisi;
void frekansHesapla() {
    printf("Bir metin giriniz lutfen: ");
    fgets(metin,sizeof(metin),stdin);
    metin[(strcspn(metin,"\n"))] = 0;
    for (int i = 0; metin[i] != '\0'; i++) {
        bilgiler[(unsigned char)metin[i]].frekans++;
    }
    for (int i=0; i<256; i++) {
        if (bilgiler[i].frekans > 0) {
            bilgiler[i].karakter=i;
            printf("%c: %d\n",i,bilgiler[i].frekans);
        }
    }
}
typedef struct TreeNode{
KarakterBilgisi bilgi;
struct TreeNode *sag;
struct TreeNode *sol;
}TreeNode;
TreeNode *kok=NULL;
TreeNode *dugumler[256];
int dugumSayisi=0;

TreeNode *dugumOlustur(void){
    TreeNode *yeni=malloc(sizeof(TreeNode));
    if (yeni==NULL) {
        return NULL;
    }
    yeni->bilgi=bilgi;
    yeni->sag=NULL;
    yeni->sol=NULL;
    return yeni;
}
void dugumleriHazirla() {
    for (int i=0; i<256;i++) {
        if (bilgiler[i].frekans > 0) {
            bilgi=bilgiler[i];
            dugumler[dugumSayisi]=dugumOlustur();
            dugumSayisi++;
        }
    }
}
int  enKucukBul() {
    int min=0;
    for (int i=1; i<dugumSayisi; i++) {
        if (dugumler[i]->bilgi.frekans < dugumler[min]->bilgi.frekans) {
            min=i;
        }
    }
    return min;
}
TreeNode *enKucukCikar() {
    int min=enKucukBul();
    TreeNode *gecici=dugumler[min];
    for (int i=min; i<dugumSayisi-1; i++) {
        dugumler[i]=dugumler[i+1];
    }
    dugumSayisi--;
    return gecici;
}
void agacOlustur() {
    while (dugumSayisi >1){
    TreeNode *sol=enKucukCikar();
    TreeNode *sag=enKucukCikar();
    bilgi.karakter='\0';
    bilgi.frekans=sol->bilgi.frekans+sag->bilgi.frekans;
    TreeNode *yeni=dugumOlustur();
    yeni->sol=sol;
    yeni->sag=sag;
    dugumler[dugumSayisi]=yeni;
    dugumSayisi++;
        }
    if (dugumSayisi == 1) {
        kok=dugumler[0];
    }
}
void kodOlustur(TreeNode *dugum,int derinlik,char *kod) {
    if (dugum==NULL) {
        return;
    }
    if (dugum->sol==NULL && dugum->sag==NULL) {
        printf("Yaprak dugume ulasildi\n");
        kod[derinlik]='\0';
        strcpy(bilgiler[dugum->bilgi.karakter].kod,kod);
        return;
    }
    kod[derinlik]='0';
    kodOlustur(dugum->sol,derinlik+1,kod);
    kod[derinlik]='1';
    kodOlustur(dugum->sag,derinlik+1,kod);
}
void kodlariGoster() {
    for (int i=0; i<256; i++) {
        if (bilgiler[i].frekans > 0) {
            printf("%c: %s\n",bilgiler[i].karakter,bilgiler[i].kod);
        }
    }
}
void sıkıstır() {
    unsigned char bayt=0;
    int bitSayisi=0;
    baytSayisi=0;
    toplamBitSayisi=0;
    for (int i=0; metin[i]!='\0';i++){
        char *karakterKodu=bilgiler[(unsigned char)metin[i]].kod;
        for (int j=0; karakterKodu[j]!='\0'; j++) {
            bayt=bayt<<1;
            if (karakterKodu[j]=='1') {
                bayt = bayt | 1;
            }
            bitSayisi++;
            toplamBitSayisi++;
        if (bitSayisi==8) {
            sıkıstırılmıs[baytSayisi]=bayt;
            baytSayisi++;
            bayt=0;
            bitSayisi=0;
        }
        }
    }
        if (bitSayisi>0) {
            bayt=bayt << (8-bitSayisi);
            sıkıstırılmıs[baytSayisi]=bayt;
            baytSayisi++;
        }
}
void geriAc(TreeNode *gecici) {
    int okunanbBitSayisi=0;
    if (gecici==NULL) {
        return;
    }
    if (gecici->sol==NULL && gecici->sag==NULL) {
        for (int i=0;i<gecici->bilgi.frekans;i++){
            printf("%c",gecici->bilgi.karakter);
    }
        return;
    }
    for (int i=0; i<baytSayisi; i++) {
        unsigned char bayt=sıkıstırılmıs[i];
        for (int j=7; j>=0; j--) {
            if (okunanbBitSayisi==toplamBitSayisi)
                return;
            int bit=(bayt >> j)&1;
            if (bit==0) {
                gecici=gecici->sol;
            }
            else {
                gecici=gecici->sag;
            }
            okunanbBitSayisi++;
        if (gecici->sol==NULL && gecici->sag==NULL) {
                printf("%c",gecici->bilgi.karakter);
            gecici=kok;
            }
        }
        }
    }
void dosyayaKaydet() {
    FILE *dosya=fopen("sıkıstırılmıs.bin","wb");
    if (dosya==NULL) {
        printf("Dosya acilamadi\n");
        return;
    }
    fwrite(&toplamBitSayisi,sizeof(int),1,dosya);
    fwrite(&baytSayisi,sizeof(int),1,dosya);
    for (int i=0; i<256; i++) {
        fwrite(&bilgiler[i].frekans,sizeof(int),1,dosya);
    }
    fwrite(sıkıstırılmıs,sizeof(unsigned char),baytSayisi,dosya);
    fclose(dosya);
    printf("Sıkıstıırlmıs veri kaydedildi\n");
}
void dosyadanOku() {
    FILE *dosya = fopen("sıkıstırılmıs.bin","rb");

    if (dosya==NULL) {
        printf("Dosya acilamadi\n");
        return;
    }
    fread(&toplamBitSayisi,sizeof(int),1,dosya);
    fread(&baytSayisi,sizeof(int),1,dosya);
    if (baytSayisi < 0 || baytSayisi > 32000) {
        fclose(dosya);
        return;
    }
    for (int i=0; i<256; i++) {
        fread(&bilgiler[i].frekans,sizeof(int),1,dosya);
        bilgiler[i].karakter=i;
    }
    fread(sıkıstırılmıs,sizeof(unsigned char),baytSayisi,dosya);
    fclose(dosya);
}
void agaciTemizle(TreeNode *dugum) {
    if (dugum == NULL) {
        return;
    }
    agaciTemizle(dugum->sol);
    agaciTemizle(dugum->sag);
    free(dugum);
}
int main() {
    frekansHesapla();
    dugumleriHazirla();
    agacOlustur();
    kodOlustur(kok,0,kod);
    kodlariGoster();
    sıkıstır();
    geriAc(kok);
    dosyayaKaydet();

    agaciTemizle(kok);
    kok=NULL;
    dugumSayisi=0;
    dosyadanOku();
    dugumleriHazirla();
    agacOlustur();
    geriAc(kok);
    agaciTemizle(kok);

    return 0;
}
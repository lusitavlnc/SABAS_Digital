#include <stdio.h>
#define BIRU  "\033[1;34m"
#define CYAN "\033[1;36m"
#define RED "\033[1;31m"
#define hapus "\033[0m"
void tampilPilihan(){
    printf("1. Sangat tidak setuju\n");
    printf("2. Tidak setuju\n");
    printf("3. Agak tidak setuju\n");
    printf("4. Agak setuju\n");
    printf("5. Setuju\n");
    printf("6. Sangat setuju\n");
}
int bacaJawaban(){
    int jwb;
    do{
        printf("(1/2/3/4/5/6): ");
        scanf("%d",&jwb);
        if (jwb<1||jwb>6){
            printf("Angka yang anda masukkan tidak valid.\n");
        }
    }while (jwb<1||jwb>6);
    return jwb;
}
void tampilHasil(int skor_ttl){
    printf("\n");
    printf("*********************************************************************");
    printf("*                          HASIL                                    *");
    printf("*********************************************************************");
    if (skor_ttl<21){
        printf(CYAN"Risiko adiksi terhadap aplikasi smartphone anda rendah ^-^ yeayyy\n");
    }else{
        printf(RED"Risiko adiksi terhadap aplikasi smartphone anda tinggi\n");
    } 
    printf("*********************************************************************\n");
}
int main(){
    int skor1, skor2, skor3, skor4, skor5, skor6, skor_ttl,jwb1,jwb2,jwb3,jwb4,jwb5,jwb6;
    printf(BIRU);
    printf("**************************************\n");
    printf("*              CELLA                 *\n");
    printf("**************************************\n");
    printf("Tidak ada jawaban benar atau salah. Mohon isi seluruh pertanyaan sesuai kondisi anda yang sebenarnya\n");
    printf("Smartphone adalah hal terpenting dalam hidup saya\n");
    tampilPilihan();
    jwb1 = bacaJawaban();
    skor1 = jwb1;
    printf("\nAktivitas saya menggunakan smartphone menyebabkan konflik\n");
    tampilPilihan();
    jwb2 = bacaJawaban();
    skor2 = jwb2;
    printf("\nMenyibukkan diri dengan smartphone adalah cara untuk mengubah suasana hati saya\n");
    tampilPilihan();
    jwb3 = bacaJawaban();
    skor3 = jwb3;
    printf("\nSaya menghabiskan waktu terus-menerus hanya untuk bermain smartphone\n");
    tampilPilihan();
    jwb4 = bacaJawaban();
    skor4 = jwb4;
    printf("\nKetika saya tidak dapat menggunakan smartphone saat ingin, saya merasa sedih\n");
    tampilPilihan();
    jwb5 = bacaJawaban();
    skor5 = jwb5;
    printf("\nJika saya mencoba mengurangi waktu menggunakan smartphone, saya semakin menggunakannya lebih lama atau lebih sering dari sebelumnya\n");
    tampilPilihan();
    jwb6 = bacaJawaban();
    skor6 = jwb6;
    skor_ttl =skor1+skor2+skor3+skor4+skor5+skor6;
    printf(hapus);
    tampilHasil(skor_ttl);
    return 0;
}
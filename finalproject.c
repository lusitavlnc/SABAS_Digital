#include <stdio.h>
#include <string.h>
//kode warna untuk tampilan di terminal
#define BIRU  "\033[1;34m"
#define CYAN "\033[1;36m"
#define RED "\033[1;31m"
#define hapus "\033[0m"
#define HIJAU  "\033[1;32m"
#define KUNING "\033[1;33m"
#define UNGU   "\033[1;35m"
//menyimpan data orang
struct Mahasiswa {
    char nama[100];
    char nim[20];
    char jurusan[50];
    int skor;
    int umur;
    char gender [10];
};
//deklarasi di awal karena isi function ada di  bawah
void isiKuesioner();
//function untuk menampilkan jawaban 1-6
void tampilPilihan(){
    printf(CYAN); 
    printf("1. Sangat tidak setuju\n");
    printf("2. Tidak setuju\n");
    printf("3. Agak tidak setuju\n");
    printf("4. Agak setuju\n");
    printf("5. Setuju\n");
    printf("6. Sangat setuju\n");
    printf(hapus); 
}
//function untuk membaca jawaban, diulang sampai angkanya 1-6
int bacaJawaban(){
    int jwb;
    do{
        printf(KUNING"(1/2/3/4/5/6): "hapus);
        scanf("%d",&jwb);
        if (jwb<1||jwb>6){
            printf(RED"Angka yang anda masukkan tidak valid.\n"hapus);
        }
    }while (jwb<1||jwb>6);
    return jwb;
}
//function untuk menapilkan hasil skor dibawah 21 rendah, 21 keatas tinggi
void tampilHasil(int skor_ttl){
    printf(BIRU);
    printf("\n");
    printf("*********************************************************************\n");
    printf("*                          HASIL                                    *\n");
    printf("*********************************************************************\n");
    if (skor_ttl<=21){
        printf(CYAN"Risiko adiksi terhadap aplikasi smartphone anda rendah ^-^ yeayyy\n");
    }else{
        printf(RED"Risiko adiksi terhadap aplikasi smartphone anda tinggi\n");
    } 
    printf(BIRU);
    printf("*********************************************************************\n");
    printf(hapus);
}
//function untuk mengurutkan data dari skor tertinggi  ke terendah dengan Bubble sort
void sortingData(struct Mahasiswa data[], int jumlah){
    int i, j;
    struct Mahasiswa sementara;

    for(i = 0; i < jumlah - 1; i++){
        for(j = 0; j < jumlah - i - 1; j++){

            if(data[j].skor < data[j+1].skor){

                sementara = data[j];
                data[j] = data[j+1];
                data[j+1] = sementara;
            }
        }
    }
    printf(UNGU"\n==========HASIL SORTING==========\n"hapus);
    printf("Data berhasil diurutkan berdasarkan skor tertinggi\n");

    for(i = 0; i < jumlah; i++){
        printf("\nData ke-%d\n", i+1);
        printf("Nama  : %s\n", data[i].nama);
        printf("NIM  : %s\n", data[i].nim);
        printf("Jurusan  : %s\n", data[i].jurusan);
        printf("Umur  : %d\n", data[i].umur);
        printf("Gender  : %s\n", data[i].gender);
        printf("Skor  : %d\n", data[i].skor);
    }
}
//function untuk mecari data berdasarkan NIM
void searchingData() {
    FILE *file;
    char nimCari[20];
    char baris[200];
    char data[1200];
    char kunci[40];
    int ditemukan = 0;

    printf(UNGU"\n========== SEARCHING DATA ==========\n"hapus);
    printf("Masukkan NIM yang ingin dicari: ");
    scanf("%19s", nimCari);

    sprintf(kunci, "NIM     : %s", nimCari);

    file = fopen("hasil_mhs.txt", "r");

    if (file == NULL) {
        printf("File tidak ditemukan!\n");
        return;
    }

    data[0] = '\0';

    while (fgets(baris, sizeof(baris), file) != NULL) {

        if (strncmp(baris, "====================================", 36) == 0) {

            if (strstr(data, kunci) != NULL) {
                printf("\nData ditemukan!\n");
                printf("%s", data);
                ditemukan = 1;
            }

            data[0] = '\0';

        } else {
            strcat(data, baris);
        }
    }

    fclose(file);

    if (!ditemukan) {
        printf("\nData dengan NIM %s tidak ditemukan.\n", nimCari);
    }
}
//function untuk membaca data dari file ke array, hasilnya jumlah data
int bacaData(struct Mahasiswa data[], int maksimal) {
    FILE *file;
    char baris[200];
    struct Mahasiswa sementara = {"", "", "", 0};
    int jumlah = 0;

    file = fopen("hasil_mhs.txt", "r");

    if (file == NULL) {
        printf("File data tidak ditemukan!\n");
        return 0;
    }

    while (fgets(baris, sizeof(baris), file) != NULL) {

        if (strncmp(baris, "Nama    : ", 10) == 0) {
            sscanf(baris, "Nama    : %99[^\n]", sementara.nama);
        }

        else if (strncmp(baris, "NIM     : ", 10) == 0) {
            sscanf(baris, "NIM     : %19[^\n]", sementara.nim);
        }

        else if (strncmp(baris, "Jurusan : ", 10) == 0) {
            sscanf(baris, "Jurusan : %49[^\n]", sementara.jurusan);
        }

        else if (strncmp(baris, "Skor    : ", 10) == 0) {
            sscanf(baris, "Skor    : %d", &sementara.skor);
        }

        else if (strncmp(baris, "Umur    : ", 10) == 0) {      
            sscanf(baris, "Umur    : %d", &sementara.umur);    
        }                                                      

        else if (strncmp(baris, "Gender  : ", 10) == 0) {      
            sscanf(baris, "Gender  : %9s", sementara.gender);  
        }                                                   

        else if (strncmp(baris, "====================================", 36) == 0) {

            if (sementara.nim[0] != '\0' && jumlah < maksimal) {
                data[jumlah] = sementara;
                jumlah++;
            }

            sementara.nama[0] = '\0';
            sementara.nim[0] = '\0';
            sementara.jurusan[0] = '\0';
            sementara.skor = 0;
        }
    }

    fclose(file);

    return jumlah;
}
//function untuk menapilkan semua data urut dari inisial nama A-Z
void viewData() { //function untuk mengurutkan data berdasarkan inisial nama
    struct Mahasiswa data[100], sementara;
    int jumlah = bacaData(data, 100);
    int i, j;
    if (jumlah == 0) {
        printf("No Data\n");
        return;
    }
    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - i - 1; j++) {
            if (strcasecmp(data[j].nama, data[j+1].nama) > 0) {
                sementara = data[j];
                data[j] = data[j+1];
                data[j+1] = sementara;
            }
        }
    }
    printf(UNGU"\n========== VIEW DATA BERDASARKAN INISIAL ==========\n"hapus);
    for (i = 0; i < jumlah; i++) {
        printf("\nData ke-%d\n", i+1);
        printf("Nama    : %s\n", data[i].nama);
        printf("Umur    : %d\n", data[i].umur);
        printf("Gender  : %s\n", data[i].gender);
        printf("Skor    : %d\n", data[i].skor);
        if (data[i].skor < 21) {
            printf("Risiko  : Rendah\n");
        } else {
            printf("Risiko  : Tinggi\n");
        }
    }
}
//function untuk menulis semua data ke file .csv
void exportData() {
    struct Mahasiswa data[100];
    int jumlah = bacaData(data, 100);
    int i;
    char nama[100], namaFile[110];
    FILE *file;

    if (jumlah == 0) {
        printf("No Data\n");
        return;
    }
    printf("Nama file: ");
    scanf("%99s", nama);
    //menambahkan .csv di belakang nama file
    sprintf(namaFile, "%s.csv", nama);
    file = fopen(namaFile, "w");
    if (file == NULL) {
        printf(RED"Gagal membuat file!\n"hapus);
        return;
    }
    //baris pertama berisi judul kolom
    fprintf(file, "Nama,Umur,Gender,Skor,Risiko\n");
    for (i = 0; i < jumlah; i++) {
        fprintf(file, "%s,%d,%s,%d,", data[i].nama, data[i].umur, data[i].gender, data[i].skor);
        if (data[i].skor < 21) {
            fprintf(file, "Rendah\n");
        } else {
            fprintf(file, "Tinggi\n");
        }
    }
    fclose(file);
    printf("Data berhasil ditulis ke file %s!\n", namaFile);
}
//function untuk menampilkan menu dan membaca pilihan user
int tampilMenu() {
    int pilihan;
    printf(UNGU);
    printf("\n");
    printf("====================================\n");
    printf("             MENU UTAMA             \n");
    printf("====================================\n");
    printf("1. Isi Kuesioner SABAS\n");
    printf("2. Sorting Data Mahasiswa\n");
    printf("3. Searching Data Mahasiswa\n");
    printf("4. View data (urut nama)\n");
    printf("5. Export Data\n");
    printf("6. Keluar\n");
    printf("====================================\n");

    printf(KUNING"Pilih menu: "hapus);
scanf("%d", &pilihan);
getchar();

return pilihan;
}

//function untuk menjalankan menu terus sampai user memilih keluar
void jalankanMenu() {
    int pilihan;
    struct Mahasiswa data[100];
    int jumlah;

    do {
        pilihan = tampilMenu();

        switch (pilihan) {
    case 1:
        isiKuesioner();
        break;

    case 2:
    jumlah = bacaData(data, 100);
    if (jumlah > 0) {
        sortingData(data, jumlah);
    } else {
        printf("Belum ada data mahasiswa!\n");
    }
    break;

    case 3:
        searchingData();
        break;

    case 4:
        viewData();
        break;

    case 5:
        exportData();
        break;
    
    case 6:
        printf("Terima kasih!\n");
        break;    

    default:
        printf("Pilihan tidak valid!\n");
    }

    } while (pilihan != 6);
}

//function untuk mengisi identitas dan kuesioner, lalu disimpan ke file
void isiKuesioner(){
    int skor1, skor2, skor3, skor4, skor5, skor6, skor_ttl,jwb1,jwb2,jwb3,jwb4,jwb5,jwb6;
    struct Mahasiswa mhs;
    FILE *file;
    printf("======================================\n");
    printf("          IDENTITAS PENGGUNA          \n");
    printf("======================================\n");
    printf("Masukkan nama    : ");
    fgets(mhs.nama, sizeof(mhs.nama), stdin);
    mhs.nama[strcspn(mhs.nama, "\n")] = '\0';
    printf("Masukkan NIM     : ");
    fgets(mhs.nim, sizeof(mhs.nim), stdin);
    mhs.nim[strcspn(mhs.nim, "\n")] = '\0';
    printf("Masukkan jurusan : ");
    fgets(mhs.jurusan, sizeof(mhs.jurusan), stdin);
    mhs.jurusan[strcspn(mhs.jurusan, "\n")] = '\0';
    do{
        printf("Masukkan umur :");
        scanf("%d",&mhs.umur);
        if (mhs.umur<1||mhs.umur>100){
            printf(RED"Umur harus 1-100\n"hapus);
        }
    }while(mhs.umur<1||mhs.umur>100);
    do {
        printf("Masukkan gender(female/male) : ");
        scanf("%9s", mhs.gender);
        if (strcmp(mhs.gender, "female") != 0 && strcmp(mhs.gender, "male") != 0) {
            printf(RED"Gender harus female atau male.\n"hapus);
        }
    } while (strcmp(mhs.gender, "female") != 0 && strcmp(mhs.gender, "male") != 0);
    printf("\n");

    printf(BIRU);
    printf("**************************************\n");
    printf("*          SABAS DIGITAL             *\n");
    printf("**************************************\n");
    printf("Tidak ada jawaban benar atau salah. Mohon isi seluruh pertanyaan sesuai kondisi anda yang sebenarnya\n");
    printf(hapus);
    printf("\nSmartphone adalah hal terpenting dalam hidup saya\n");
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
    file = fopen("hasil_mhs.txt", "a");
    if (file != NULL) {
    fprintf(file, "====================================\n");
    fprintf(file, "IDENTITAS PENGGUNA\n");
    fprintf(file, "Nama    : %s\n", mhs.nama);
    fprintf(file, "NIM     : %s\n", mhs.nim);
    fprintf(file, "Jurusan : %s\n", mhs.jurusan);
    fprintf(file, "Umur    : %d\n", mhs.umur);
    fprintf(file, "Gender  : %s\n", mhs.gender);
    fprintf(file, "Skor    : %d\n", skor_ttl);
    if (skor_ttl < 21) {
        fprintf(file, "Risiko  : Rendah\n");
    } else {
        fprintf(file, "Risiko  : Tinggi\n");
    }
    fprintf(file, "====================================\n\n");
    fclose(file);
    printf("\nData berhasil disimpan!\n");
    } else {
    printf("\nGagal menyimpan data!\n");
    }
    printf(hapus);
    tampilHasil(skor_ttl);
}

int main() {
    jalankanMenu();
    return 0;
}
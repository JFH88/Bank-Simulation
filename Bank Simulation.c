/*
	FLOWCHART
	DECISION AND BOOLEAN
	Program Simulasi Bank Tanpa Uang
	Oleh Jeffrey Ferdinand Hartono
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

int akses = 0;
unsigned int saldo = 0;

int transaksiBerikut(){
	//mengecek apakah masih ingin transaksi lagi
	int berikut, respon;
	printf("Apakah anda masih ingin melakukan transaksi lagi?\n");
	printf("1. Ya\n");
	printf("2. Tidak\n");
	printf("Respon anda : ");
	scanf("%d", &respon);
	switch(respon){
		case 1: berikut=1;
			break;
		case 2: berikut=0;
			break;
		default: berikut=1;
	}
	return berikut;
}

int nominal(){
	//menanyakan nominal uang yang ingin ditransaksikan
	int angkaNominal, nominal;
	int nom = 0;
	//nom untuk mengecek. jika angka yang diinputkan tidak sesuai, maka program akan berulang
	while(nom == 0){
		printf("Nominal transaksi yang bisa dilakukan:\n");
		printf("1. Rp.50.000,00\n");
		printf("2. Rp.100.000,00\n");
		printf("ketikkan nominal transaksi anda : ");
		scanf("%d", &angkaNominal);
		switch(angkaNominal){
			case 1: 
				nominal = 50000;
				nom++;
				break;
			case 2: 
				nominal = 100000;
				nom++;
				break;
			default: printf("maaf, nominal tersebut tidak tersedia\n");
		};
	};
	return nominal;
}

int setor(){
	//melakukan proses penyetoran uang
	int nominalSetor = nominal();
	int lembar = 0;
	printf("masukkan jumlah lembar uang anda : ");
	scanf("%d", &lembar);
	saldo+=lembar*nominalSetor;
	printf("saldo anda sekarang %d rupiah\n", saldo);
	return saldo;
}

int tarik(){
	//melakukan proses penarikan uang
	int nominalTarik = nominal();
	int lembar = 0;
	printf("Masukkan jumlah lembar uang anda : ");
	scanf("%d", &lembar);
	int cek = lembar * nominalTarik;
	if(cek > saldo)
	{
		printf("maaf, saldo anda tidak mencukupi\n");
	}else{
		saldo-=cek;
		printf("penarikan seumlah %d berhasil", cek);
	}
	printf("saldo anda sekarang %d rupiah\n", saldo);
	return saldo;
}

int transfer(){
	//melakukan proses transfer uang
	char nomorTransfer[9];
	int nominalTransfer = nominal();
	int lembar = 0;
	printf("Masukkan jumlah lembar yang ingin anda transfer : ");
	scanf("%d", &lembar);
	int cek = lembar*nominalTransfer;
	if(saldo < cek)
	{
		printf("maaf, saldo anda tidak mencukupi\n");
	}else{
		printf("Masukkan 9 digit nomor rekening yang ingin anda transfer : ");
	    scanf("%s", nomorTransfer);
	    if(strlen(nomorTransfer) == 9){
	    	saldo-=cek;
			printf("Transfer %d ke nomor rekening %s berhasil\n", cek, nomorTransfer);
		}else{
			printf("nomor rekening yang anda masukkan tidak 9 digit. Transfer gagal\n");
		};
	};
	printf("saldo anda sekarang %d rupiah\n", saldo);
	return saldo;
}

int sudah(){
	//menanyakan apakah masih ada transaksi lain
	int keluar,respon;
	printf("Apakah anda yakin transaksi anda telah selesai?\n");
	printf("1. Ya\n");
	printf("2. Tidak\n");
	printf("Respon : ");
	scanf("%d", &respon);
	switch(respon){
		case 1: keluar=0;
			break;
		case 2: keluar=1;
			break;
		default: keluar=1;
	};
	return keluar;
}

void mulai(){
	//program utama yang akan dijalankan
	akses = 1; // sudah dideklarasikan di atas
	int selesai;
	while(akses==1){
		//selama user ingin melakukan transaksi(akses=1), program akan berulang
			int transaksi = 0; //untuk menerima input user yang berisi kode transaksi yang diinginkan
			printf("Saldo anda sekarang adalah %d rupiah\n", saldo);
			printf("Berikut adalah daftar transaksi yang kami sediakan:\n");
			printf("1. Setor\n");
			printf("2. Tarik\n");
			printf("3. Transfer\n");
			printf("4. Exit\n");
			printf("Silahkan ketikkan nomor jenis transaksi yang ingin anda lakukan : ");
			scanf("%d", &transaksi);
			switch(transaksi){
				case 1: setor();
					break;
				case 2: tarik();
					break;
				case 3: transfer();
					break;
				case 4: akses = sudah();
					break;
				default: printf("maaf, transaksi tersebut tidak tersedia. Silahkan pilih transaksi yang benar\n");
			}
			if(transaksi != 4){ //kalau user mengetikkan angka 4(exit)
				// mengecek apakah ingin transaksi
				akses = transaksiBerikut();
			}
	}
}

int main()
{
	printf("Selamat datang di Simulasi Bank Tanpa Uang\n");
	mulai();
	printf("Terima kasih telah mengunjungi Simulasi Bank Tanpa Uang\n");
	return 0;
}

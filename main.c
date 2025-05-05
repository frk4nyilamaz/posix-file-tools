#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_PATH_LENGTH 256

void dosya_olustur() {
    char dosya_adi[MAX_PATH_LENGTH];
    printf("Oluşturmak istediğiniz dosyanın adını girin: ");
    scanf("%s", dosya_adi);
    FILE *dosya = fopen(dosya_adi, "w");
    if (dosya == NULL) {
        printf("Dosya oluşturulamadı.\n");
        return;
    }
    fclose(dosya);
    printf("%s oluşturuldu.\n", dosya_adi);
}

void dosya_sil() {
    char dosya_adi[MAX_PATH_LENGTH];
    printf("Silmek istediğiniz dosyanın adını girin: ");
    scanf("%s", dosya_adi);
    if (remove(dosya_adi) == 0)
        printf("%s silindi.\n", dosya_adi);
    else
        printf("Dosya silinemedi.\n");
}

void dosya_kopyala() {
    char kaynak[MAX_PATH_LENGTH], hedef[MAX_PATH_LENGTH];
    printf("Kopyalanacak dosyanın adını girin: ");
    scanf("%s", kaynak);
    printf("Kopyalanacak dosyanın hedef adını girin: ");
    scanf("%s", hedef);
    FILE *kaynak_dosya = fopen(kaynak, "r");
    FILE *hedef_dosya = fopen(hedef, "w");
    if (kaynak_dosya == NULL || hedef_dosya == NULL) {
        printf("Dosya kopyalanamadı.\n");
        return;
    }
    char karakter;
    while ((karakter = fgetc(kaynak_dosya)) != EOF)
        fputc(karakter, hedef_dosya);
    fclose(kaynak_dosya);
    fclose(hedef_dosya);
    printf("%s dosyası %s adıyla kopyalandı.\n", kaynak, hedef);
}

void dosya_tasi() {
    char kaynak[MAX_PATH_LENGTH], hedef[MAX_PATH_LENGTH];
    printf("Taşınacak olan dosyanın adını girin: ");
    scanf("%s", kaynak);
    printf("Dosyanın taşınacağı dizinin adını girin: ");
    scanf("%s", hedef);
    if (rename(kaynak , hedef)  == 0 )
        printf("%s dosyası %s dizinine taşındı.\n", kaynak, hedef);
    else
        printf("Dosya taşınamadı.\n");
}

void dosya_yenidenAdlandır() {
    char kaynak[MAX_PATH_LENGTH] , yeni_isim[MAX_PATH_LENGTH];
    printf("Adını değiştirmek istediğiniz dosyayı girin: ");
    scanf("%s", kaynak);
    printf("Dosyaya yeni ismi verin: ");
    scanf("%s", yeni_isim);
    if (rename(kaynak, yeni_isim) == 0 )
        printf("%s dosyası %s ismi ile değiştirildi...\n" , kaynak, yeni_isim);
    else        
        printf("Dosya ismi değiştirilemedi...\n");
}

void dosya_icerikListele() {
    char dosya[MAX_PATH_LENGTH];
    printf("İçeriğini görmek istediğiniz dosyanın adını girin: \n");
    scanf("%s" , dosya);
    int fd = open(dosya, O_RDONLY);
    if(fd == -1){
        printf("Dosya açma başarısız...\n");
        return;
    }
    printf("Dosyanın içeriği: \n");
    char karakter;
    while (read(fd, &karakter , 1) != 0)
        printf("%c", karakter);
    close(fd);
}

void dosyaya_yaz() {
    char dosya[MAX_PATH_LENGTH];
    printf("Yazmak istediğiniz dosyayı açın: \n");
    scanf("%s", dosya);
    int fd = open(dosya, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1){
        printf("Dosya açma başarısız...\n");
        return;
    }
    char girdi[MAX_PATH_LENGTH];
    ssize_t yazilan_bayt;
    printf("Bir karakter dizisi girin (bitti yazarak sonlandırın):\n");
    while (1) {
        scanf(" %s", girdi);
        if (strcmp(girdi, "bitti") == 0)
            break;
        
        yazilan_bayt = write(fd, girdi, strlen(girdi));
        if (yazilan_bayt == -1) {
            printf("Yazma hatası...\n");
            break;
        }
    }
    close(fd);
}

int main() {
    int secim;
    while (1) {
        printf("\nDosya Yönetim Aracı\n");
        printf("1. Dosya Oluştur\n");
        printf("2. Dosya Sil\n");
        printf("3. Dosya Kopyala\n");
        printf("4. Dosya Taşı\n");
        printf("5. Dosya Yeniden Adlandır\n");
        printf("6. Dosya ve Dizin İçeriğini Listele\n");
        printf("7. Dosya İçeriğini Görüntüle\n");
        printf("8. Dosyaya İçerik Yazın\n");
        printf("9. Çıkış\n");
        printf("Yapmak istediğiniz işlemi seçin: ");
        scanf("%d", &secim);

        switch (secim) {
            case 1:
                dosya_olustur();
                break;
            case 2:
                dosya_sil();
                break;
            case 3:
                dosya_kopyala();
                break;
            case 4:
                dosya_tasi();
                break;
            case 5:
                dosya_yenidenAdlandır();
                break;
            case 6:
                dosya_icerikListele();
                break;
            case 7:
                dosya_icerikListele();
                break;
            case 8:
                dosyaya_yaz();
                break;
            case 9:
                printf("Çıkış yapılıyor...\n");
                exit(0);
            default:
                printf("Geçersiz seçim!\n");
        }
    }
    return 0;
}

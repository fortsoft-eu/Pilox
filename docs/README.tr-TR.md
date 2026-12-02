# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · **Türkçe** · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Yerel Windows özelleştirmesi.

## Kullanım

Pilox.exe dosyasını çalıştırın. Pilox bildirim alanında çalışır. Menüyü açmak için simgesine sağ tıklayın.

Ayarlar · Yardım · Hakkında · Çıkış

Windows 11’de varsayılan olarak etkin seçenekler: Windows 10 tarzında Alt+Tab; Kare pencere köşeleri; Kompakt
görev çubuğu; Kompakt Başlat menüsü; Windows 10 sürükleyici bağlam menüleri; Noktayla başlayan dosya ve
klasörleri gizle. Pencere görünümü: Sistem.

## Ayarlar

- **Pencereler:** Windows 10 tarzında Alt+Tab; Kare pencere köşeleri; Pencere görünümü.
- **Görev çubuğu:** Kompakt görev çubuğu; Retro ses düzeyi denetimini kullan; Gizli simgeler okunu canlandır.
- **Başlat menüsü:** Kompakt Başlat menüsü; Yumuşak kaydırmayı devre dışı bırak; Kaydırma çubuklarını her
  zaman göster; Dosya konumunu açmayı her zaman sun; Ayarlar simgesi.
- **Dosya Gezgini:** Windows 10 sürükleyici bağlam menüleri; Noktayla başlayan dosya ve klasörleri gizle;
  Dosya Gezgini başlığını ve simgesini gizle.
- **Genel:** Uygulama dili; Ayarları XML biçiminde kaydet; Windows ile başlat; Kaydedilmemiş değişiklikler
  için uyar; XML içe aktar…; XML dışa aktar…

**Kaydet:** Kaydet, seçimleri kaydeder ve etkinleştirmeden önce pencereyi kapatır.

**İptal:** Henüz uygulanmamış değişiklikleri iptal eder.

**Uygula:** Uygula, seçimleri kaydeder ve pencereyi açık tutar.

Etkinleştirme hataları kaydedilmiş seçimleri silmez.

Seçilen sekme ve pencere durumu, seçilen depolama konumuna kaydedilir. Taşan sekme başlıkları üzerindeki fare
tekerleği, seçili sekmeyi değiştirmeden başlıkları kaydırır.

## Pencereler

### Windows 10 tarzında Alt+Tab

Pencere önizlemeleri sunan bağımsız Alt+Tab değiştiricisi. İlk etkinleştirme ExplorerPatcher değiştirici
ayarlarını içe aktarır. Kapatıldığında önceki değiştirici geri yüklenir.

### Kare pencere köşeleri

Pilox, genel DWM API’sini ve bir pencere olayı kancasını kullanır. Bir uygulamanın sıfırladığı tercih,
saniyede bir yapılan sonraki denetimde yeniden uygulanır. Değişiklikler yalnızca bellektedir; Windows
dosyaları değiştirilmez. Özellik kapatıldığında her pencerenin önceki tercihi geri yüklenir. Zorla
sonlandırmadan sonra ilgili uygulamaları yeniden açın.

### Pencere görünümü

1. Sistem
2. Temasız başlık çubukları
3. Windows Basic başlıkları
4. Windows Standard başlıkları
5. Windows Classic başlıkları

Sistem, sistem çerçevesini geri yükler. Windows Basic başlıkları, Windows Standard başlıkları ve Windows
Classic başlıkları yalnızca başlık çubuklarını ve çerçeveleri değiştirir; pencerelerin içindeki denetimleri
değiştirmez.

### Windows Basic başlıkları

Windows Basic konsol pencerelerini (PowerShell ve Komut İstemi), Windows Terminal’i, UWP/WinUI pencerelerini
ve standart başlığı olmayan pencereleri atlar. Dosya Gezgini klasör pencereleri hariç tutulmaya devam eder.
Keskin köşeler bu pencerelere de uygulanır.

Bu seçenek DWM çerçeve çizimini kapatır ve sistemin temel çerçevesini zorlar. Denetim stilleri ve
uygulamaların çizdiği içerik değişmez. Seçeneği kapatmak veya Pilox’tan çıkmak önceki çerçeve çizim durumunu
geri yükler.

### Temasız başlık çubukları

Yalnızca başlık çubuklarını ve pencere çerçevelerini değiştirir. İç denetimler değişmez.

## Görev çubuğu

30 DIP düğmeler ve 16 DIP simgeler içeren Windows 11 görev çubuğu. İlk etkinleştirme Microsoft’tan
eşleşen simgeleri indirir. Kapatma veya çıkış özgün düzeni geri yükler. Windows 11 x64 gerektirir.

**Retro ses düzeyi denetimini kullan** (Kompakt görev çubuğu): `[x] Windows 7`; `[ ] Windows 10`.

İlerleme penceresi yalnızca elle başlatmanın ardından gerekli dosyalar indirilirken görünür. Görev Zamanlayıcı
Pilox’u /startup veya -startup ile başlattığında gizli kalır. Kayıtlı dosyalar yeniden kullanılırken pencere
gösterilmez.

Pencere, toplam indirme ilerlemesini ve tahmini kalan süreyi gösterir. Hazırlık tamamlandığında dolu ilerleme
çubuğu kısa bir süre görünür kalır.

### Gizli simgeler okunu canlandır

Kapatıldığında gizli simgeler oku sabit kalır.

## Başlat menüsü

Görev çubuğundan bağımsız olarak özgün Windows 10 Başlat menüsünü gösterir. Devre dışı bırakmak veya çıkmak
önceki modu geri yükler. Windows 11 x64 gerektirir.

Kompakt Başlat menüsünde “Yumuşak kaydırmayı devre dışı bırak” fare tekerleğiyle yumuşak kaydırmayı kapatır;
özgün kaydırmayı korumak için kutuyu işaretsiz bırakın.

### Kaydırma çubuklarını her zaman göster

Varsayılan olarak açıktır. Kompakt Başlat’ta gerekli kaydırma çubukları, imleç üzerine getirilmeden görünür
kalır. Windows ayarını izlemek için kapatın. Bu değişikliği uygulamak Başlat’ı yeniden yükler.

### Dosya konumunu açmayı her zaman sun

Uygulamanın menüsüne dosya konumunu açan bir komut ekler.

### Ayarlar simgesi

Varsayılan olarak açıktır. Kompakt Başlat’ın sol sütununda özgün Ayarlar düğmesini gösterir. Win+I ile aynı
Windows Ayarlarını açar.

## Dosya Gezgini

Windows 10 sürükleyici bağlam menüleri ile klasör pencerelerinin başlıklarını ve simgelerini gizleme, Ayarlar
içinde ayrı seçeneklerdir. İkisi de kaydedilir; gizleme varsayılan olarak kapalıdır. Bunları değiştirmek görev
çubuğu modunu değiştirmez.

### Noktayla başlayan dosya ve klasörleri gizle

Noktayla başlayan adlar (.git gibi) dizin listelerinde gizli olarak bildirilir. Diskteki öznitelikler
değişmez. Seçim kaydedilir ve başlangıçta açıktır. Değişiklikten sonra klasörü yenileyin; gizli dosyaları
gösterme seçeneği bu öğeleri yine gösterir.

Dosya Gezgini dahil hook kabul eden grafik uygulamalar için geçerlidir. Konsollar ve korumalı işlemler kapsam
dışında kalabilir.

## Genel

### Uygulama dili

Pilox 36 dil seçeneği sunar. Ayarlardan dili seçin; seçiminiz sonraki başlatma için kaydedilir.
Başlangıçta Windows arayüzünün dili, desteklenmiyorsa ABD İngilizcesi kullanılır. Yerleşik yardım
çevrimdışı çalışır.

### Ayarları XML biçiminde kaydet

Bu seçenek etkinleştirildiğinde ayarlar ve pencere konumları %AppData%\FortSoft\Pilox\settings.xml dosyasına
kaydedilir. Aksi halde Windows kayıt defterine kaydedilir.

XML kaydedildikten sonra HKCU\SOFTWARE\FortSoft\Pilox kaldırılır; kayıt defterine kaydetmek otomatik XML
dosyasını kaldırır.

Kaydetme ve dışa aktarma, BOM içeren UTF-8 kullanır. İçe aktarma, BOM içeren veya içermeyen XML dosyalarını
kabul eder.

Dışa aktarma, ayarların bir kopyasını seçilen XML dosyasına kaydeder. İçe aktarma, ayarları bir XML
dosyasından yükleyip kaydeder.

### Windows ile başlat

Windows oturumu açıldığında Pilox’u otomatik olarak başlatır.

### Kaydedilmemiş değişiklikler için uyar

Kaydedilmemiş değişikliklerle ayarlar kapatılırken değişikliklerin kaydedilip kaydedilmeyeceği sorulur. Bu
uyarı varsayılan olarak açıktır ve Genel sekmesinden kapatılabilir.

## Yardım

F1 — Yardım.

Yardım ve Hakkında pencerelerinde Ctrl+F aramayı açar, F3 ve Shift+F3 sonraki ve önceki eşleşmeyi bulur,
Ctrl+P yazdırmayı açar. Windows 11 yeni sistem yazdırma iletişim kutusunu kullanır. Bu pencereleri kapatmak
Pilox’u kapatmaz.

Arama, geçerli oturum boyunca en fazla 30 ifadeyi ve bunların arama seçeneklerini hatırlar.

## Uyumluluk

Pilox, Windows 8, Windows Server 2012 ve sonrası için tasarlanmıştır. Bazı özellikler Windows 11 x64
gerektirir. Sisteme uygulanamayan seçenekler gri ve devre dışı gösterilir.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — kullanılamayan seçenekler: Kare pencere köşeleri; Görev
çubuğu; Başlat menüsü; Windows 10 tarzında Alt+Tab; Windows 10 sürükleyici bağlam menüleri. Kullanılabilen
seçenekler: Noktayla başlayan dosya ve klasörleri gizle; Sistem; Temasız başlık çubukları; Windows Basic
başlıkları; Windows Standard başlıkları; Windows Classic başlıkları; Dosya Gezgini başlığını ve simgesini
gizle.

## Komut satırı

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Derleme

Pilox.slnx dosyasını MSVC v145 x86/x64 araçları ve Windows SDK 10.0.26100.0 yüklü Visual Studio’da açın veya
aşağıdaki komutları kullanın. Statik bağlanan çalışma zamanı ayrı kurulum gerektirmez. Çıktı:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Lisans

[license.txt](../license.txt)

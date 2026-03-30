# My_Mediaplayer (Win32 + C++)

Bu depo, Win32 API ile geliştirilen temel bir masaüstü media player başlangıç sürümünü içerir.

## Klasör yapısı

- `include/`
  - `resource.h` -> Menü/kontrol ID sabitleri.
  - `IPlayer.h` -> Oynatıcı için soyut arayüz.
  - `MciPlayer.h` -> MCI tabanlı basit backend (ilk sürüm: WAV odaklı).
  - `MainWindow.h` -> Ana pencere sınıfı ve UI/event yönetimi.
- `src/`
  - `App.cpp` -> `wWinMain` ve uygulama başlangıcı.
  - `MainWindow.cpp` -> Win32 pencere, kontroller, mesaj işleme.
  - `MciPlayer.cpp` -> MCI komutlarıyla open/play/pause/stop.
- `resources/`
  - `app.rc` -> Menü tanımları.

## Derleme (Visual Studio)

1. Visual Studio'da **Empty Project** veya **Windows Desktop Application** oluşturun.
2. `include`, `src`, `resources` altındaki dosyaları projeye ekleyin.
3. C/C++ ayarlarında ek include dizinine `$(ProjectDir)include` ekleyin.
4. `resources/app.rc` dosyasını Resource Files altında projeye dahil edin.
5. Unicode karakter seti seçin (**Use Unicode Character Set**).
6. Build edin (`Debug x64` veya `Release x64`).

> Kod içinde `#pragma comment(lib, "comctl32.lib")` ve `#pragma comment(lib, "winmm.lib")` yer aldığı için ek linker ayarı gerektirmez.

## Mevcut çalışan özellikler

- Ana pencere açılışı/kapanışı.
- Menü: `File > Open`, `File > Exit`, `Help > About`.
- Butonlar: `Open`, `Play`, `Pause`, `Stop`.
- Dosya seçme (`GetOpenFileNameW`) ve seçilen dosyanın UI'de gösterimi.
- WAV odaklı MCI open/play/pause/stop.
- Status bar güncellemeleri ve hata durumlarında `MessageBox`.
- Yeniden boyutlandırmada kontrol yerleşimi.

## Placeholder/TODO alanları

- Volume slider gerçek ses seviyesine bağlanmadı.
- Seek/progress slider henüz oynatma pozisyonuna bağlı değil.
- Şimdilik backend MCI + waveaudio odaklı.

## Sonraki adımlar

- `IPlayer` için farklı backend implementasyonları (ör. Media Foundation).
- Gerçek süre/konum güncellemesi için timer + query destekleri.
- Volume/seek komutlarının backend'e bağlanması.
- Playlist, repeat/shuffle, metadata ve kapak görseli.

# PPSA38500 (GTA VI) çalışma notları ve yol haritası

Bu belge, PPSA38500 hedefi için fork inceleme ve entegrasyon çalışmalarında AI
asistanına bağlam sağlamak ve tester'ın sonuçlarını kaydetmek için kullanılır.
Durum bölümleri özellikle doğrulanmış olanlarla henüz denenmemiş olanları ayırır.

## Hedef

- **Oyun:** Grand Theft Auto VI (GTA VI)
- **Oyun kimliği:** PPSA38500
- **Ana hedef:** KytyPS5 tabanında bu oyunu çalıştırmaya yönelik olarak farklı
  fork'lardaki yararlı değişiklikleri incelemek ve uygun olanları bir araya getirmek.
- **Tester:** Kullanıcı. Her değişiklikten sonra oyun testi ve sonuç geri bildirimi
  kullanıcıdan gelecek.
- **Test bilgisayarı:** AMD Radeon RX 6700 XT, 32 GB DDR4 RAM, AMD Ryzen 5 5600X.
- **Öncelikli entegrasyon hedefi:** Kullanıcının Windows bilgisayarı. Linux'a özgü
  BC-250 kodunun Windows'a doğrudan taşınabileceği varsayılmamalı; ortak emülasyon
  mantığı ile işletim sistemi, sürücü ve donanım bağımlılıkları ayrı incelenmeli.

Bu çalışma belirli bir oyun veya firmware dosyasını dağıtmaz. Yasal olarak edinilmiş
oyun dosyalarıyla test yapılmalıdır.

## İncelenecek kaynaklar

| Kaynak | Bu çalışmadaki rolü | Mevcut bilgi ve doğrulama durumu |
|---|---|---|
| [KytyPS5/KytyPS5](https://github.com/KytyPS5/KytyPS5) | Resmî upstream ve uyumluluk/bug raporları için referans | 2026-12-02 kontrolünde `main` başındaki commit `86a5da13` idi. Yerel checkout bunun doğrudan dalı değil; ayrıntı aşağıda. |
| [Erlou93/KytyPS5-Erlou](https://github.com/Erlou93/KytyPS5-Erlou) | Ghost of Yotei / daha yeni oyun uyumluluğu için incelenecek | Repo açıklaması Ghost of Yōtei odaklı. Kullanıcının bildirimine göre Ghost of Yotei çalışıyor; PPSA38500 raporu bulunamadı. |
| [superkeka/KytyPS5-Native](https://github.com/superkeka/KytyPS5-Native) | Linux ve BC-250, RDNA 2 APU çalışmaları | Native GPU yolu ile bazı ortak emülatör kodları içeriyor. PPSA38500 için ayrı test raporu bulundu; Windows'a taşınabilirliği sınırlı ve henüz incelenmedi. |
| [Senaxx/KytyPS5](https://github.com/Senaxx/KytyPS5) | Geniş oyun denemeleri, AMD/Vulkan değişiklikleri | Kullanıcının bildirdiğine göre GTA 6, Wolverine ve Astro Bot gibi oyunları deniyor. PPSA38500'e özgü rapor bulunamadı; AMD için bir Vulkan workaround adayı bulundu. |

Bir fork'ta oyunun çalıştığına dair bildirim, ilgili değişikliklerin bu makinede
çalışacağını veya PPSA38500'e yardımcı olacağını tek başına göstermez. Her aday
değişiklik kod ve bağımlılıklarıyla incelenmeli; lisans ve atıflar korunmalı; küçük,
izole bir adım olarak aktarılıp derlenmeli ve tester tarafından kontrol edilmelidir.
Fork'lar topluca birleştirilmemeli.

## Şu anki durum

### Doğrulanmış

- Yerel çalışma ağacı `main` dalında ve inceleme sırasında temizdi.
- Yerel GitHub deposu `Mic0Lee/KytyPS5`, `Jetsku/KytyPS5` fork'udur; `origin`
  Mic0Lee, `upstream` ise Jetsku olarak ayarlanmıştır. Çalışma anındaki HEAD:
  `dd9f9901` (2026-11-18). Bu nedenle kullanıcı tarafından belirtilen
  `KytyPS5/KytyPS5` resmî deposu referans upstream'dür; eldeki checkout ise
  Jetsku tabanlı deneysel daldır. Şimdilik değişiklikler bu mevcut checkout
  üzerinde tutulacak, upstream'den toplu birleştirme yapılmayacaktır.
- Bu depo, KytyPS5 tabanlı deneysel bir ağaçtır; mevcut belgelerinde U59 renderer
  çalışmaları, Linux x86-64 derleme notları ve çeşitli oyunlara ait deneysel
  ayarlar bulunur.
- Depo belgeleri Ghost of Yotei için bazı test/ayar notları içerir; bunlar
  PPSA38500 testinin yapıldığı anlamına gelmez.
- Kullanıcının bildirdiği test bilgisayarı özellikleri yukarıda kayıtlıdır.

### Henüz yapılmadı / kanıt yok

- Dört kaynağın tam commit/diff incelemesi ve özellik bazlı karşılaştırması
  tamamlanmadı; yalnızca repo geçmişi, ilk PPSA38500 araması ve ilgili birkaç
  commit incelendi.
- Fork branch'leri topluca birleştirilmedi. Senaxx'tan tek bir bellek ayarı
  aşağıda açıklanan şekilde taşındı; diğer adaylar test/uyumluluk gerekçesi
  olmadan eklenmedi.
- `vma.cpp` değişen çeviri birimi Linux/Clang ile derlendi. Tam `kyty_emulator`
  build'i `compileWatch.cpp` içindeki exception handling, Linux/macOS'ta
  exceptions kapalı derlendiği için durdu. Bu dosyaya iki platformda da hedefli
  `-fexceptions` eklendi; aynı Linux job'ında tanılama dosyasındaki değişken
  yeniden tanımlaması da düzeltildi. Bu CI düzeltmeleri push edildi ancak yeni
  workflow run'ında henüz doğrulanmadı.
- PPSA38500 bu çalışma kapsamında başlatılmadı; açılış, menü, oynanış, grafik,
  kararlılık veya performans sonucu kaydedilmedi.
- Windows RX 6700 XT sisteminde bu hedef için derleme ya da test yapılmadı.

## İlk kaynak taraması (2026-12-02)

### PPSA38500 için bulunan test kanıtları

- [Upstream raporu #2651](https://github.com/KytyPS5/KytyPS5/issues/2651):
  2026-11-30 upstream build'iyle Windows/NVIDIA RTX 3090'da oyun menüye kadar
  geliyor. Mevcut shader store `--shader-cache` ile yüklenirken 10 iş parçacıklı
  warm-up sırasında NVIDIA sürücüsünde illegal-instruction GPU fault/TDR
  görülmüş; aynı rapor cache kapalıyken temiz bir çalışma kaydetmiş. Raporda
  seri warm-up test build'i önerilmiş, fakat sonuç henüz doğrulanmış değil.
  Logda ayrıca `pA8xxaySl7A[VideoOut][VideoOut][Func]` unresolved import'u var.
  Bu importun varlığı shader-store TDR'sinin nedeni olduğunu kanıtlamaz; rapor
  ikisini ayrı sorunlar olarak gözlemliyor. NVIDIA bulgusu RX 6700 XT için
  doğrudan kanıt değildir.
- [Native raporu #43](https://github.com/superkeka/KytyPS5-Native/issues/43):
  BC-250/Linux native modunda GTA VI'nin oynanışa ulaştığı (~25-30 FPS), fakat
  dakikalar sonra oyunun kendi `int 0x41` RAGE assertion'ıyla çıktığı rapor
  edilmiş. Yorumlarda benzer çökme başka bir sistemde de görülürken daha yeni
  bir nightly ile yaklaşık 10 saat çökmesiz kullanım iddiası da var; bu sonuç
  bağımsız doğrulanmış veya Windows'ta tekrarlanmış değildir.
- [Upstream raporu #2601](https://github.com/KytyPS5/KytyPS5/issues/2601), farklı
  bir build ve sistemde ilk kurulum ekranlarından sonra siyah ekran bildirmiş.
  Sonuçlar build'e ve donanıma göre değişiyor; bunlar senin sisteminde henüz
  test edilmedi.
- Tam PPSA38500 metniyle yapılan arama Erlou ve Senaxx depolarında eşleşme döndürmedi.
  Bu, depoların tamamında kesinlikle hiç destek kodu olmadığı anlamına gelmez;
  yalnızca bu taramada hedefe özgü açık kanıt bulunmadı.

### Loglardan doğrulanan API/NID boşlukları

Upstream GTA VI raporları oyunun kullandığı bazı import'ları açığa çıkarıyor;
bu, tam import tablosu değildir ve unresolved log satırı tek başına oyunun
orada çöktüğünü kanıtlamaz. Özellikle #2557 logu aşağıdaki altı AGC size-query
NID'sini ve AMPR PRT tahsis NID'sini aynı başlangıç oturumunda gösteriyor.

| Logdaki NID | Bulunan API / anlam | Değişiklik ve karar |
|---|---|---|
| `pA8xxaySl7A` | `sceVideoOutSetGlobalBlendSpace`; [upstream PR #2568](https://github.com/KytyPS5/KytyPS5/pull/2568) aynı unresolved import için `handle, space, option` imzasını ve minimal stub davranışını öneriyor. Parametrelerin gerçek renk uzayı davranışı doğrulanmış değil. | VideoOut handle doğrulaması, parametre logu, `OK` sonucu ve NID kaydı eklendi. Kompozitörün blending/color-space davranışı değiştirilmedi; bu bir unblocker stub'ıdır, HDR/SDR doğruluğu iddiası değildir. |
| `yu17wG8L5FI` | Upstream'in NID kaydı Trinity donanım yetenek sorgusu olarak bağlanmış. `Config::Ps5ProEnabled()` üzerinden yanıt verir; varsayılan/base modda false. | Kernel export'u eklendi ve Trinity testine config eşlemesi eklendi. |
| `da1Sm8-QDoU`, `oz6zQq1JwCE` | AGC ACB/DCB atomic-memory paket boyutu sorguları; upstream ve bağımsız AGC tabloları 9 DWORD / 36 byte veriyor. | İki size-query export'u eklendi; packet writer veya atomic-memory semantiği eklenmedi. |
| `Y-5vneiBtzk`, `0ZOG0jc9nRg`, `+u6dKSLWM2o` | ACB event-write, ACB rewind ve DCB command-parser stall size query'leri; mevcut packet üreticilerinin düzeninden sırasıyla 8, 8 ve 8 byte. | Boyut API'leri ve NID'leri eklendi. |
| `ZJCgt+aPHAU`, `d3lKWPM6odc` | `sceAmprAmmCommandBufferMapAsPrt` ve `sceAmprAmmCommandBufferAllocatePaForPrt`; sırasıyla PRT aralığını ayırma ve doğrudan bellekten fiziksel sayfalarla eşleme. | `MapAsPrt` ve `AllocatePaForPrt` AMM kayıt/yürütme hattına eklendi. PRT fiziksel tahsisleri doğrudan bellek ayırıcısından alınır ve AMM unmap/PRT replacement sırasında serbest bırakılır. Bu logla gelen ilk uygulama; Windows oyun testi ve varsa sonraki PRT komutlarının doğrulanması bekleniyor. |

Önceki PPSA38500 Windows logu, TLS çökmesinden sonra `0xf000000000` PRT adresinde
eşlenmemiş yazma olduğunu ve AMPR import'larının çözümsüz kaldığını gösterdi.
Tam `930cef3` Kyty logunda `first-flip frame=5`, `loading-start frame=20` ve
3840x2160 `RenderColorTarget` kayıtları var: oyun flip ve render-target
işlemine ulaşıyor, ancak bunlar ekranda görüntünün gerçekten sunulduğunu
kanıtlamıyor. Crash'teki `rax=0x8002000c` yine `KERNEL_ERROR_ENOMEM`; fakat tam
log bunun doğrudan VRAM/PS5 fiziksel bellek tükenmesi olduğunu göstermiyor.
Öncesinde `0xf000000000` adresine `0x19000000` (400 MiB) doğrudan bellek
eşlemesi başarılı. Hemen crash öncesi `KernelReserveVirtualRange` aynı adreste
`0x00d00000` boyutunda, `flags=0x00400090` ve 64 KiB alignment ile rezervasyon
istiyor. `FIXED | NO_OVERWRITE` nedeniyle mevcut aralıkla çakışma, yerel
`KernelReserveVirtualRange` uygulamasında ENOMEM döndürüyor. Bu nedenle en
güçlü bulgu PRT VA aralığında çakışan eşleme/rezervasyon; hangi AMM işleminin
bu aralığı canlı bıraktığı ve oyunun neden aynı VA'yı tekrar rezerve ettiği
AMM trace olmadan kesin değil. Görüntü sorunu ayrıca doğrulanmalı.

Bu çakışma için PRT placeholder aralıkları normal rezervasyonlardan ayrı bir
range türü olarak izleniyor. `KernelReserveVirtualRange` yalnızca isteğin
tamamı fiziksel sayfalarla eşlenmemiş PRT placeholder'larından oluşuyorsa
`FIXED | NO_OVERWRITE` isteğine izin veriyor ve aralığı normal rezervasyona
dönüştürüyor; tahsis edilmiş PRT sayfaları ve diğer tüm çakışmalar hâlâ
`KERNEL_ERROR_ENOMEM` döndürüyor. PRT regresyon testi bu iki durumu,
`--prt-only` filtresiyle ayrı çalıştırılabilecek şekilde kapsıyor. Değişen
`memory.cpp` ve PRT test çeviri birimleri `clang++ -fsyntax-only` ile başarılı
kontrol edildi; runtime testi çalıştırılmadı, çünkü mevcut test hedefini
linklemek geniş emulator bağımlılıklarını derlemeyi gerektiriyor. Oyun görüntüsü
de kullanıcıda tekrar test edilmeden doğrulanmış sayılmayacak.

`ea1c6d9` ile yapılan Windows denemesinde oyun introdan ana menüye ulaştı ve
sonraki dakikalarda düzenli flip üretti (çoğunlukla 30 FPS); ancak loading
ilerlemedi. İki `AllocatePaForPrt` (`kind=3`) komutu
`0x8002000d` (`KERNEL_ERROR_EACCES`) döndürdü:
`0xf000000000+0x7f0000` ve `0xf000800000+0x590000`. Paylaşılan trace bağlamı,
bu aralıklardan önce `0xf000000000+0xd00000` için sabit `NO_OVERWRITE`
rezervasyon ve aynı aralığa başarılı direct-memory eşlemesi gösteriyor
(`dmem=0x30c0e0000`). İki başarısız PRT tahsisi de bu 13 MiB eşlemeyle
örtüşüyor; ikincisi aralığın son 0x90000 baytında PRT placeholder'ına taşıyor.
Bu nedenle ret, VRAM/RAM yetersizliği değil, PRT tahsisinin mevcut Direct
aralık türünü kabul etmemesiydi. APR `anim_concat.rpf` okumasındaki son `EFAULT`
bu AMM tahsis hatalarının ardından geliyor.

`AllocatePaForPrtMemory` mevcut fixed-map uygulaması olan
`KernelMapDirectMemory2` üzerinden eşlediği için, `Reserved`/`Prt` yanında
`Direct` aralıklarını da hedef olarak kabul edecek şekilde dar kapsamlı
düzeltildi. Eşleme, var olan Direct view'i normal fixed-map temizleme yolu ile
kaldırıyor; PRT tahsisine ait doğrudan bellek yaşam döngüsü izlenmeye devam
ediyor. Regresyon testi, bir sayfası Direct ve kalanı boş PRT olan karışık span'i
aynı PRT tahsisiyle değiştirmeyi kapsıyor. İki değişen C++ çeviri birimi
`clang++ -fsyntax-only` kontrolünden geçti; tam test hedefi ortamda
`glslangValidator` bulunmadığı için derlenemedi ve runtime testi çalıştırılmadı.
Henüz bu kodu içeren Windows build'iyle oyun testi yapılmadı.

Önceki paylaşılan tam logda ne `Guest assert trap ... stepped over` ne de
`AMM trace:` satırı vardı; o çalıştırmada tanılama değişkenlerinin emulator
sürecine geçtiği doğrulanamamıştı. Sonraki kısa çalıştırmada `KYTY_AMM_TRACE=1`
ile AMM trace alındı. `KYTY_GUEST_ASSERT_CONTINUE=1` ise yalnızca tanılama
amacıyla kullanılmalı; kalıcı varsayılan yapılmamalı ve oyunun sağlıklı
çalıştığını kanıtlamaz.

`fc6f820` ile yapılan sonraki Windows denemesinde önceki loading aşaması geçti;
bu kez `0x902c05eb4` guest PC'sinde `0xffffffffffffffff` okuma erişim ihlali
oluştu. Crash context guest adresinin ayrılmamış/eşlenmemiş olduğunu ve o
adreste queued AMM map bulunmadığını bildiriyor; önceki PRT `EACCES`/APR
`EFAULT` hataları bu logda yok. Kayıtlardaki tek çağrılmış unresolved import
`8ntsRd07EQA`, TextToSpeech2 `Speak` olarak tanımlandı; mevcut kütüphaneye
başarı döndüren no-op export'u eklendi. Bu çağrının crash'e neden olduğu
kanıtlanmadı; yeni build testi sonraki adım.

Ek kaynak: upstream [#2571](https://github.com/KytyPS5/KytyPS5/issues/2571),
[#2557](https://github.com/KytyPS5/KytyPS5/issues/2557) ve
[#2600](https://github.com/KytyPS5/KytyPS5/issues/2600) logları; resmi upstream
AGC size-query değişikliği [`86a5da13e483`](https://github.com/KytyPS5/KytyPS5/commit/86a5da13e483).

### Forklardan ilk teknik adaylar

- Senaxx'taki [`a0c18eb173`](https://github.com/Senaxx/KytyPS5/commit/a0c18eb173)
  commit'i AMD sürücülerinde sparse BDA page-table boş sayfalarını ortak bir
  zero page'e bağlayan bir workaround ve sürücü-seçim testi ekliyor. Yerel
  checkout'ta zaten `KYTY_BDA_PAGETABLE_SPARSE` ile açılan, varsayılanı kapalı
  bir sparse BDA page table var; boş sayfaların sıfır okunması için Vulkan'ın
  `residencyNonResidentStrict` özelliğine dayanıyordu. Bu checkout'a doğrudan
  cherry-pick yerine uyarlanarak `KYTY_ZERO_PAGE_TABLE` ile opt-in AMD
  zero-page alias, `sparseResidencyAliased` feature gating ve RADV 26.2+
  sürüm istisnası eklendi. Varsayılan sparse tablo ayarı kapalı kaldı;
  `KYTY_ZERO_PAGE_TABLE=0|1` ile sürücü seçimi zorlanabilir. Birim testi seçim
  mantığını doğrular, GPU davranışını doğrulamaz; RX 6700 XT veya GTA VI üzerinde
  sonuç iddia edilmiyor.
- Senaxx'taki [`ec6c3f1846`](https://github.com/Senaxx/KytyPS5/commit/ec6c3f1846)
  VMA aygıt-bellek blok boyutunu 256 MiB'den 64 MiB'ye düşürüyor. Yerel checkout
  zaten `KYTY_VMA_BLOCK_MB` override'ına sahipti; bu commit'in 64 MiB varsayılanı
  [`vma.cpp`](../src/graphics/host_gpu/vma.cpp) içine taşındı ve override
  korundu (256, eski VMA varsayılanına dönmek için kullanılabilir). Kaynak
  ölçümleri başka bir oyun/VRAM kısıtında yapılmış; RX 6700 XT veya GTA VI için
  kazanç kanıtı değildir. Değişen çeviri birimi derlendi; tam emulator build'i
  ve oyun testi henüz tamamlanmadı.
- Native fork'ta `src/graphics/native_gpu`, BC-250/ Linux sürücü ve Decky
  entegrasyonları bulunuyor. Bunlar Windows'a doğrudan alınacak kod değildir.
  `host_gpu`, `guest_gpu`, shader recompiler ve ortak kernel katmanındaki
  değişiklikler ayrı ayrı incelenebilir.
- Üç topluluk dalının upstream `main` ile karşılaştırması yüzlerce commit
  farklılığı gösteriyor. Toplu merge yerine tek bir değişikliği, bağımlılıkları
  ve testleriyle seçmek zorunludur.

## PS5 oyunlarının kullanabileceği API'ler ve Native kodunun Windows'a taşınması

"Konsolün yüzde yüzünü kullanan oyun" belirli bir API listesi değildir. Oyun,
gereken işlevleri PS5'in `libSce*` kütüphanelerinden ve kernel arayüzlerinden
çağırır; en ileri grafik yolu bile donanımın her API'sini kullanmak zorunda
değildir. PPSA38500'ün gerçek import listesi veya çalışma zamanı çağrıları bu
çalışmada elde değil. Aşağıdakiler Kyty'nin desteklediği PS5 katmanlarından
hareketle olası kategorilerdir, GTA VI için doğrulanmış bir çağrı listesi değildir.

| Alan | Bir oyunun isteyebileceği işler | Emulator tarafındaki karşılığı |
|---|---|---|
| Modül yükleme ve ABI | ELF import/NID çözümleme, `libSce*` modüllerini yükleme, thread başlatma | Loader ve runtime linker; eksik veya hatalı export oyunun daha başta durmasına neden olabilir. |
| Grafik ve compute | `libSceAgc` / `Graphics5Driver`; DCB/ACB komut tamponları, PM4, draw/dispatch, bariyer, event ve GPU adresleri | AGC HLE ve guest GPU komut işlemcisi PS5 davranışını yorumlar; host renderer bunu Vulkan işlerine çevirir. İlgili yerel kod: [`agc.cpp`](../src/libs/agc.cpp), [`libAgcDriver.cpp`](../src/libs/libAgcDriver.cpp), [`guest_gpu/command_processor`](../src/graphics/guest_gpu/command_processor). |
| Bellek ve eşzamanlama | Kernel sanal/doğrudan bellek, GPU/CPU paylaşımlı adresler, event, semaphore, mutex ve beklemeler | `libSceKernel`, `src/kernel` ve GPU bellek yöneticileri; konsolun UMA ve zamanlama varsayımları masaüstünde birebir bulunmayabilir. |
| Görüntü ve ses | Video-out/flip, audio output, AJM/NGS iş akışları, ses uzamsallaştırma | Host ekran, ses aygıtı ve scheduler katmanlarına uyarlama gerekir; mevcut HLE örnekleri `videoOut.cpp`, `audio.cpp`, `libAudio2.cpp` ve `ajm.cpp` içindedir. |
| Girdi ve sistem hizmetleri | `libScePad`/DualSense, sysmodule, kullanıcı, save-data, dosya sistemi, trophy ve çevrimiçi servisler | OS aygıtları ve çevrimiçi servislerin bulunabilirliği değişir; bazı işlevler yalnızca API şekli değil, konsol servisinin davranışını da emüle etmeyi gerektirir. Örnekler: [`libPad.cpp`](../src/libs/libPad.cpp), [`libSaveData.cpp`](../src/libs/libSaveData.cpp), [`libKernel.cpp`](../src/libs/libKernel.cpp). |

### Native forkundan ne alınabilir?

Native forkun [README'si](https://github.com/superkeka/KytyPS5-Native/blob/main/README.md)
onu BC-250 / PS5 GPU'sunda Linux altında yerel GPU işi çalıştıran bir yol olarak
tanımlar: donanım GFX komutlarını hafifçe çevirir; Vulkan sunum ve fallback için
kalır. Bu mimari, Windows'ta Kyty'nin Vulkan renderer'ının yerine takılabilecek
genel bir backend değildir.

| Native bileşeni | Windows için değerlendirme |
|---|---|
| CPU üstünde çalışan PM4 analiz/çeviri ve saf karar yardımcıları | Kaynak kodu ve testleri incelenmeye değer. Ancak [`nativePm4`](https://github.com/superkeka/KytyPS5-Native/blob/main/src/graphics/native_gpu/nativePm4.h) çıktısı amdgpu GFX ring'i içindir; Windows'ta bu çıktıyı GPU'ya doğrudan göndermek yerine yalnızca analiz/diagnostic veya mevcut guest-PM4 → Vulkan yoluna aktarılabilecek semantik için kullan. |
| Shader tarayıcı/patcher | Ayrıştırıcı ve test yaklaşımı taşınabilir; uygulanan düzeltme donanıma özgüdür. Native'in [`shaderPatcher`](https://github.com/superkeka/KytyPS5-Native/blob/main/src/graphics/native_gpu/shaderPatcher.h) açıklaması `v_dot2c_f32_f16` için BC-250'ye özgü bir davranış farkını yamaladığını söylüyor. BC-250 gfx1013 ile RX 6700 XT'nin gfx1031'i farklı hedefler; bu patch'i Windows'taki AMD kartına kanıt olmadan uygulamamalıyız. |
| `nativeJobsAhead`, ACB sıralama ve watchdog gibi saf mantık | İşletim sisteminden bağımsız algoritmalar olabilir; fakat yalnızca aynı yarış/sıralama problemi bu checkout'ta gösterilirse tek tek uyarlanmalı. Native'deki CPU-only testler faydalı bir test tasarımı örneğidir. |
| `gemBacking`, `nativeKfd`, `nativeSubmit`, `nativeShadow` | Doğrudan taşınmamalı. Bunlar Linux DRM/GEM, `/dev/kfd`, `AMDKFD_IOC_*`, `ioctl`/`mmap`, doorbell ve amdgpu kuyruk/ring varsayımlarına dayanır. [`nativeKfd.h`](https://github.com/superkeka/KytyPS5-Native/blob/main/src/graphics/native_gpu/nativeKfd.h) ve [`nativeSubmit.h`](https://github.com/superkeka/KytyPS5-Native/blob/main/src/graphics/native_gpu/nativeSubmit.h) bu bağımlılıkları açıkça gösteriyor. Windows'ta GPU işleri WDDM sürücüsünün yönettiği Vulkan/D3D12 gibi API'lerden gönderilmeli; Linux KFD ioctlları Windows'ta mevcut değildir. |
| GFX1013 shader blob'ları ve display-copy assembly | BC-250/PS5 GPU nesline özel; farklı GPU ISA'sında veya Windows sürücüsünde yeniden kullanılacağı varsayılamaz. |

**En gerçekçi aktarım alanı** Native GPU backend'i değil; aynı anlamı taşıyan
AGC/HLE, kernel, guest PM4 çözümleme, bellek tutarlılığı ve shader yorumlama
iyileştirmeleridir. Bunun için Native ile mevcut checkout'taki aynı dosyaların
diff'i, değişikliğin hangi katmanda olduğu ve Linux/BC-250 bağımlılıkları
incelenmeli; yalnızca platformdan bağımsız davranış küçük patch olarak
alınmalıdır. Oyun binary'sinin yasal bir kopyası olmadan PPSA38500'ün kesin
import/API listesini veya hangi HLE fonksiyonunda takılacağını söylemek mümkün
değildir.

### Native commitlerinden aday taraması (2026-12-02)

Son Native `main` commitleri aynı isimli dosyalarla karşılaştırıldı; aşağıdakiler
toplu merge önerisi değil, tek tek değerlendirme notlarıdır:

| Kaynak | Yerel durum ve Windows taşınabilirliği | Karar |
|---|---|---|
| [`eaee3ff21a57`](https://github.com/superkeka/KytyPS5-Native/commit/eaee3ff21a57), `agc: size queries and packet patches` | `agc.cpp` / `libAgcDriver.cpp` içine AGC size, packet writer/patcher API'leri ve NID export'ları ekliyor. Yeni packet writer'larından bazılarının opcode'ları yerel guest parser'da desteklenmiyor. | **Seçmeli aktarım yapıldı:** desteklenen AcquireMem, branch, ReleaseMem, WaitRegMem ve WriteData packet'leri için patch API'leri ile payload-offset sorgusu eklendi. GDS/PRIME_UTCL2 gibi opcode üreten writer'lar parser desteği olmadan özellikle alınmadı. |
| [`2d6807329c0e`](https://github.com/superkeka/KytyPS5-Native/commit/2d6807329c0e), `savedata: transactions stage writes and drop them unless committed` | `libSaveData.cpp` içinde transaction resource oluşturma/silme, yazılabilir mount'ları staging kopyasına alma ve commit/unmount semantiği ekliyor. `std::filesystem` tabanlı olduğundan ilke olarak Windows'a taşınabilir; yerel `SaveDataPrepare` / `SaveDataCommit` şu an transaction publish etmiyor. | Potansiyel ortak HLE iyileştirmesi; çok dosya ve rollback davranışı içerdiğinden title import kanıtı ve odaklı save-data testleri olmadan taşımayı ertele. |
| [`75f1e9ced473`](https://github.com/superkeka/KytyPS5-Native/commit/75f1e9ced473), `memory: AMM pool pages become resident as AMM maps them` | Değişiklik Native `GemBacking` üzerinde Linux GPU-bellek residency zamanlamasını kullanıyor. Windows'taki VMA/Vulkan yaşam döngüsü aynı değil. | Native residency kodunu taşıma; yalnızca demand-based residency fikrini mevcut BufferCache/memory tracker tasarımıyla ayrıca değerlendir. |
| [`19bc6e059d04`](https://github.com/superkeka/KytyPS5-Native/commit/19bc6e059d04), GS thread-pointer opcode prefix düzeltmesi | Native `runtimeLinker.cpp` içindeki özel fault tanıma yoluna küçük bir prefix taraması ekliyor. Yerel `runtimeLinker.cpp` içinde aynı GS thread-pointer opcode tanıma yolu yok; birebir uygulanacak eşdeğer kod bulunmuyor. | Doğrudan cherry-pick etme; aynı GS/TLS arızası logda görülürse yerel loader yolu için bağımsız düzelt. |
| [`24b507a90f3d`](https://github.com/superkeka/KytyPS5-Native/commit/24b507a90f3d), AJM batch concurrency | AJM iş sırası, decoder durum paylaşımı ve worker concurrency üzerinde büyük bir değişiklik. İşletim sisteminden bağımsız parçaları olabilir ama zamanlama davranışını değiştiriyor. | Audio/AJM arızası veya çağrı izi olmadan şimdi taşımak riskli; final test logunda AJM hatası varsa tekrar incele. |

**Aşama:** İlk fork taraması yapıldı; Senaxx'tan VMA 64 MiB varsayılanı
taşındı (`KYTY_VMA_BLOCK_MB` override'ı korunuyor) ve AMD zero-page workaround'ı
yerel sparse BDA mimarisine uyarlandı. BDA sparse ayarı varsayılan kapalı.
Native AGC commit'inden yerel PM4 parser'ının desteklediği packet patch API'leri
ve NID export'ları seçilerek eklendi; desteklenmeyen opcode üreten writer'lar
ertelendi. Diğer Native commitleri ve Windows taşınabilirlik sınırları tabloda
kaydedildi. Bu turda test çalıştırılmadı; kullanıcı testleri son aşamada yapacak.
GTA VI loglarında görülen güvenli AGC boyut sorguları, Trinity sorgusu ve
VideoOut global blend-space import'u da eklendi. PRT fiziksel bellek tahsisi
sonraki `930cef3` değişikliğinde eklendi; odaklı kaynak derlemeleri başarılı,
fakat regresyon test fonksiyonu henüz çalıştırılmadı.
Pinned submodule'lar ve geçici glslang aracıyla önceki CMake configure
başarılıydı; `vma.cpp` derlendi. Tam emulator build'i değiştirilmemiş
`compileWatch.cpp` dosyasındaki exceptions ayarı yüzünden tamamlanmadı. Yeni
sürücü politikası testi CTest'te geçti; `bufferCache.cpp`, `streamBuffer.cpp`
ve `vulkanWindow.cpp` GCC ile derlendi. Bu değişiklikler için tam emulator
build'i ve Windows build'i henüz tamamlanmadı; RX 6700 XT oyun testi yok.

Sonraki adım: Windows build'ini doğrula; ardından kullanıcı 64 MiB varsayılanı
ile `KYTY_VMA_BLOCK_MB=256` karşılaştırmasını aynı oyun/build ayarlarında yapsın.
Build/oyun sürümü, Windows ve AMD sürücü sürümü; bellek kullanımı, son erişilen
oyun aşaması ve Kyty logu kaydedilsin. Shader-cache sorunu görülürse cache
kapalı/açık sonuçları da ayrı raporlansın. Bu kanıttan önce fork'u topluca
birleştirme.

## Çalışma ve test sırası

1. Ana dalın başlangıç commit'ini ve build talimatlarını kaydet.
2. Fork'ları ve hedefle ilgili commit'leri karşılaştır; değişiklikleri konuya,
   bağımlılıklara ve platforma göre sınıflandır.
3. Bir değişiklik kümesini seçip gerekçesini, kaynak commit'ini ve beklenen
   etkisini kaydet. Büyük, ilgisiz birleştirmeler yapma.
4. Değişikliği ayrı ve geri alınabilir bir commit olarak uygula; Windows build
   ve ilgili testleri çalıştır.
5. Test edilebilir build'i kullanıcıya ver. Kullanıcıdan sonuç gelmeden oyunun
   çalıştığını veya iyileşme olduğunu iddia etme.
6. Sonucu aşağıdaki kayıt tablosuna ekle; başarısızlıkları, logları ve geri
   alınan değişiklikleri de sakla.

### Her testte kaydedilecekler

- Build/commit kimliği, tarih ve işletim sistemi
- GPU modeli ve sürücü sürümü; oyun sürümü/title ID
- Kullanılan ayarlar ve değişiklikler
- Son aşama: başlamadı / açılış / menü / oynanış / çöktü
- Görsel hata, takılma, performans ölçümü ve tekrarlanabilirlik
- Hata logu veya ilgili kesit (kişisel bilgileri paylaşmadan)

### Varsayılan tanılama logu

Emülatör açıldığında varsayılan olarak `kyty-diagnostics.log` oluşturulur; normalde
emülatör `.exe` dosyasının yanına, o klasör yazılamıyorsa çalışma klasörüne düşer.
Yeni başlatmada dosya temizlenir; emülatörün kendi yeniden başlatma zincirinde
aynı dosyaya eklenir. Oyun klasörünü veya kullanıcı dosyalarını taramaz.

Log; build/OS/CPU ve oyun kimliğini, her 30 saniyede süreç ve sistem CPU/RAM
kullanımı ile disk okuma-yazma hızını, aynı aralıkta oyun flip'leri arasındaki
frame pacing özetini (ortalama, 1 ms çözünürlüklü p95/p99 alt sınırları, en kötü
aralık ve 50 ms üzeri hıçkırık sayısı), Vulkan GPU adı, heap kullanımı/bütçesi ve
PS5 misafir bellek tahsisi/eşlemeleri/page-table sayaçlarını kaydeder. Flip
aralığı GPU'nun gerçek çalışma süresi değildir; GPU kullanım yüzdesi de Windows'ta
bu kodun güvenilir biçimde okuyabildiği bir sayaç olmadığından `n/a` kalır. İlk
kez görülen unresolved import'lar ve önemli hata satırları da olay olarak
kaydedilir; olaylar kopya satırlara ve 500 farklı kayda kadar sınırlanır.
Mevcut ayrıntılı `KYTY_VRAM_STATS=1` dökümü isteğe bağlı kalır ve ayrı dosyaya
gider.

## Değişiklik ve test günlüğü

| Tarih | Kaynak / commit | Değişiklik | Build sonucu | Tester sonucu | Karar |
|---|---|---|---|---|---|
| 2026-12-02 | Senaxx `ec6c3f1846` | VMA large-heap block default 64 MiB; `KYTY_VMA_BLOCK_MB` override korundu | `vma.cpp` derlendi; tam build `compileWatch.cpp` exceptions ayarında durdu | RX 6700 XT testi bekleniyor | Windows build + 64/256 MiB A/B |
| 2026-12-02 | Senaxx `a0c18eb173` | AMD sparse BDA zero-page alias uyarlaması; `KYTY_ZERO_PAGE_TABLE` kontrolü | Politika CTest geçti; ilgili 3 çeviri birimi derlendi | GPU davranışı doğrulanmadı | Windows ve AMD sürücüsünde test gerekli |
| 2026-12-02 | Native `eaee3ff21a57` | Mevcut guest-PM4 kapsamındaki AGC packet patch API'leri/NID'leri; parser'da olmayan opcode writer'ları alınmadı | Yeni değişiklikler için build/test çalıştırılmadı | Kullanıcı testi bekleniyor | Oyun loglarıyla import ve packet akışı doğrula |
| 2026-12-02 | Upstream `86a5da13e483`, issues #2557/#2571/#2600/#2651 | AGC size-query NID'leri, Trinity query ve VideoOut blend-space stub eklendi; PRT fiziksel bellek tahsisi ertelendi | NID/size ve Trinity testleri eklendi, çalıştırılmadı | PPSA38500 tekrar testi bekleniyor | Loglarda yeni import/ilerleme olup olmadığını kaydet |
| 2026-12-02 | Yerel tanılama | Varsayılan `kyty-diagnostics.log`; CPU/RAM/disk, Vulkan/PS5 bellek ve 30 saniyelik guest-flip frametime özeti; önemli olaylar | Build/test çalıştırılmadı | Kullanıcının oyun logu bekleniyor | Flip aralığı GPU çalışma süresi değildir; logu paylaşırken kişisel bilgileri gözden geçir |
| 2026-12-02 | CI düzeltmesi | Tanılama kaynak dosyasındaki platformlar arası isim çakışması düzeltildi; `compileWatch.cpp` için Linux/macOS'ta hedefli exception derlemesi açıldı | Push edildi; yeni CI ile doğrulama bekleniyor | Beklemede | En son `main` SHA'sında Linux/macOS build'i çalıştır |
| 2026-12-02 | Windows CI linker düzeltmesi | `ShaderRecompilerComputeTests` içindeki VideoOut initializer bildirimi/çağrısı gerçek `Libs::LibGen5` namespace'ine taşındı | Kaynak düzeltildi; Windows CI ile doğrulama bekleniyor | Beklemede | Yeni `main` build'inde test hedefinin linklenmesini doğrula |
| 2026-12-02 | CI platform başlığı düzeltmesi | `hleWaitStats.h`, MSVC'te `<intrin.h>`; x86-64 Clang/GCC'te `<x86intrin.h>` kullanacak şekilde ayrıldı | Önceki run'da Windows build/test/artifact başarılı; Linux `intrin.h` bulunamadığı için durdu; yeni Linux CI bekleniyor | Beklemede | Push sonrası Linux build'i, Windows mevcut artifact'i doğrula |
| 2026-12-03 | PPSA38500 erken çökme / guest TLS | Eboot `MOV R13, qword ptr FS:[0]` çalıştırırken FS base Windows'ta 0 olduğundan null read; loader TLS patch'i yalnızca REX `0x48` ve GPR 0-7'yi eşliyordu, bu REX `0x4c`/R13 talimatını kaçırıyordu. Tarayıcı artık REX.R ile 16 register'ı tanıyor; TLS stubları R8-R15 çıktısını ve kayıtlarını destekliyor. Ayrıca crash özetini varsayılan tanı loguna ekledim. | Odaklı testler eklendi; standalone Clang decoder/stub check geçti; tam build/test çalıştırılmadı | RX 6700 XT'de yeniden test bekleniyor | Yeni build'de açılışı dene; kalan çöküşte `HOST_CRASH` olayını ve tam `_kyty.txt` hata bağlamını paylaş |
| 2026-12-03 | PPSA38500 PRT sonrası test (`930cef3`) | İlk logda `first-flip` ve `0x8002000c` (`KERNEL_ERROR_ENOMEM`) vardı; bellek sayacı yüksek olsa da ENOMEM'in kaynağı henüz bilinmiyordu. | İlk Windows tanılama logu incelendi; yeni build/test yapılmadı | FPS/ilk flip görüldü, görünür görüntü yok | Tam Kyty logunu al; hata bağlamını API çağrılarıyla eşleştir |
| 2026-12-03 | PPSA38500 tam log (`930cef3`) | `0xf000000000` adresine 400 MiB doğrudan eşleme başarılı; sonrasında aynı başlangıç adresine 13 MiB `KernelReserveVirtualRange` (`FIXED | NO_OVERWRITE`) isteği geldi ve `INT 0x41` / ENOMEM ile durdu. Kaynakta no-overwrite çakışması ENOMEM döndürüyor. Logda AMM trace/assert-continue marker'ı yok. | Tam Kyty logu incelendi; `git diff --check` dışında build/test gerekmedi | `first-flip frame=5`, loading frame 20 ve 3840x2160 render-target kayıtları var; kullanıcı görüntü alamıyor | AMM unmap/map sırasını `KYTY_AMM_TRACE=1` ile doğrula; env'leri aynı CMD'den launcher'a aktar |
| 2026-12-03 | PPSA38500 boş PRT aralığını yeniden rezerve etme | PRT placeholder ayrı range türü oldu; yalnızca tamamen boş PRT span'inde `FIXED | NO_OVERWRITE` rezervasyonuna izin veriliyor. Eşlenmiş PRT sayfaları ve diğer çakışmalar reddedilmeye devam ediyor. | Sadece `memory.cpp` ve PRT test çeviri birimleri derlendi; derleme başarılı, runtime testi çalıştırılmadı | Windows oyun testi bekliyor | `virtual_memory_allocation_tests --prt-only` ile test et; yeni emulator build'inde görüntü çıkışını doğrula |
| 2026-12-03 | PPSA38500 ana menü / loading takılması (`ea1c6d9`) | Intro ve ana menüye ulaşıldı, düzenli flip var. İki `AllocatePaForPrt` (`kind=3`) komutu `EACCES` döndürüyor; ardından APR `anim_concat.rpf` hedefinin eşlenmesini bekleyip `EFAULT` alıyor. Bu kaynakta hedef span'in `Reserved`/`Prt` olmamasına işaret ediyor; komut sırası logda yok. | Yeni 42.9 MB logda hedefli arama yapıldı; kaynak değişikliği yapılmadı | Ana menü var; loading ilerlemiyor | `KYTY_AMM_TRACE=1` ile yeni kısa deneme; hedef VA'larda AMM map/unmap sırasını karşılaştır |
| 2026-12-03 | PPSA38500 direct/PRT çakışması | Yeni trace, `0xf000000000+0xd00000` direct eşlemesinin (`dmem=0x30c0e0000`) daha sonraki iki PRT tahsisiyle örtüştüğünü kanıtladı. `AllocatePaForPrtMemory` hedef doğrulaması Direct span'lerini kabul ediyor; AMM'nin fixed map'i önceki direct view'i kaldırıyor. Karışık Direct+Prt regresyon testi eklendi. | İki değişen C++ çeviri birimi `clang++ -fsyntax-only` geçti. Tam test hedefi, ortamda `glslangValidator` bulunmadığı için derlenemedi; runtime testi çalıştırılmadı. | Yeni Windows build ve loading sonucu bekleniyor | `virtual_memory_allocation_tests --prt-only` ve PPSA38500 Windows loading testini çalıştır |
| 2026-12-03 | PPSA38500 sonraki loading crash (`fc6f820`) | Önceki loading aşaması geçti; guest PC `0x902c05eb4`'te ayrılmamış `0xffffffffffffffff` adresine read AV. Logda eski PRT/AMM hata kodları yok. Çağrılmış tek unresolved import `TextToSpeech2Speak` (`8ntsRd07EQA`) için mevcut lib stub desenine uygun no-op başarı export'u eklendi; crash sebebi olduğu kanıtlanmadı. | Yeni değişiklik için test/build bekleniyor | Yeni Windows build ile tekrar test bekleniyor | `Speak` unresolved satırının kalktığını ve crash/ilerlemeyi gözlemle; gerekirse crash trace'ini karşılaştır |

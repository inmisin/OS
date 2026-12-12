[🇹🇷 Türkçe](#türkçe) | [🇬🇧 English](#english)

---

<a name="türkçe"></a>
# 📈 Geliştirme Günlüğü ve Öğrenme Eğrisi

Bu belge, sıfırdan işletim sistemi geliştirme sürecinde aşılan teknik kilometre taşlarını ve karşılaşılan temel sorunların nasıl çözüldüğünü listeler.

### 1. 16-Bit Bootloader ve BIOS Kesmeleri (Interrupts)
- **Zorluk:** `bootloader.asm` içinde diski okumak için BIOS'un `int 0x13` kesmesi çağrıldığında sistemin sonsuz döngüye girip kilitlenmesi ("Booting from Floppy..." yazısında kalması).
- **Çözüm:** BIOS kesmelerinin çalışabilmesi için donanım kesmelerinin açık olması gerektiği anlaşıldı. Disk okuma işleminden hemen önce `sti` (Set Interrupt Flag) komutu ile kesmeler açıldı ve Korumalı Moda geçmeden önce `cli` (Clear Interrupt Flag) ile tekrar kapatıldı.

### 2. GDT ve 32-Bit Korumalı Moda Geçiş (Protected Mode)
- **Zorluk:** 16-bit Gerçek Moddan 32-bit Korumalı Moda geçerken işlemci boru hattında (pipeline) kalan eski komutların temizlenmesi ve Code Segment (`CS`) yazmacının güncellenmesi gerekliliği.
- **Çözüm:** `CR0` yazmacındaki PE (Protection Enable) biti `1` yapıldıktan hemen sonra donanımsal bir "Uzak Zıplama" (Far Jump - `jmp 0x08:init_32bit`) yapılarak işlemcinin yeni duruma adapte olması sağlandı.

### 3. C Çekirdeğinin Derlenmesi ve Bellek Modeli
- **Zorluk:** Çekirdeği C diliyle (`-m32` bayrağıyla) derlerken `_GLOBAL_OFFSET_TABLE_` referans hatası alınması.
- **Çözüm:** Derleyicinin işletim sisteminden bağımsız, statik bir makine kodu üretmesi için `Makefile` içerisindeki `CFLAGS` değişkenine `-fno-pic` ve `-fno-pie` bayrakları eklendi.

### 4. VGA Metin Modu Sürücüsü (Framebuffer)
- **Zorluk:** Ekrana yazılan karakterlerin birbirinin üzerine binmesi ve önceki BIOS yazılarının (SeaBIOS) ekranda kalması. Ayrıca 8-bit karakter ve 8-bit renk kodunu 16-bit bellek adresine güvenle yazmak.
- **Çözüm:** 
  - Ekranı `0x0F20` (Siyah arka plan + boşluk) ile dolduran `clean_screen()` fonksiyonu yazıldı. 
  - Bellek atamalarında pointer hatalarını engellemek için `uint16_t` veri tipi ve bit kaydırma (`(0x0F << 8) | char`) kullanıldı. 
  - İmlecin konumunu takip etmek için global bir `cursor_pos` değişkeni oluşturuldu.

---

<a name="english"></a>
# 📈 Development Log & Learning Curve

This document outlines the technical milestones achieved and the solutions to the core challenges encountered during the development of this OS from scratch.

### 1. 16-Bit Bootloader and BIOS Interrupts
- **Challenge:** The system hanging and getting stuck at the "Booting from Floppy..." stage when calling the BIOS `int 0x13` interrupt to read from the disk in `bootloader.asm`.
- **Solution:** Realized that hardware interrupts must be enabled for BIOS disk services to function. The `sti` (Set Interrupt Flag) command was added right before the disk read, and interrupts were disabled again using `cli` before transitioning to Protected Mode.

### 2. GDT and 32-Bit Protected Mode Transition
- **Challenge:** The need to flush the processor pipeline of 16-bit instructions and update the Code Segment (`CS`) register when transitioning from 16-bit Real Mode to 32-bit Protected Mode.
- **Solution:** Executed a "Far Jump" (`jmp 0x08:init_32bit`) immediately after setting the PE (Protection Enable) bit in the `CR0` register to `1`, forcing the CPU to adapt to the new state.

### 3. Compiling the C Kernel and Memory Model
- **Challenge:** Encountering an undefined reference to `_GLOBAL_OFFSET_TABLE_` when compiling the kernel in C (using the `-m32` flag).
- **Solution:** Added the `-fno-pic` and `-fno-pie` flags to `CFLAGS` in the `Makefile` to force the compiler to generate position-dependent, bare-metal executable code.

### 4. VGA Text Mode Driver (Framebuffer)
- **Challenge:** New characters overwriting each other, leftover BIOS text (SeaBIOS) remaining on the screen, and safely writing an 8-bit character and 8-bit color code to a 16-bit memory address.
- **Solution:** 
  - Created a `clean_screen()` function that fills the screen with `0x0F20` (Black background + space).
  - Used the `uint16_t` data type and bitwise shifting (`(0x0F << 8) | char`) to prevent pointer arithmetic errors.
  - Implemented a global `cursor_pos` variable to accurately track the cursor's location across function calls.
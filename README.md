[🇹🇷 Türkçe](#türkçe) | [🇬🇧 English](#english)

---

<a name="türkçe"></a>
# İşletim Sistemi Projesi 💻

Sıfırdan geliştirilen, x86 mimarisine sahip ve 32-bit Korumalı Modda çalışan temel bir işletim sistemi çekirdeği projesidir.

## 🚀 Özellikler
- BIOS üzerinden disk okuma yapabilen **özel 16-bit Bootloader**.
- Global Descriptor Table (GDT) kurulumu ve **32-Bit Korumalı Moda** geçiş.
- Tamamen C dili ile yazılmış ve `-m32` ile derlenen **Kernel (Çekirdek)** mimarisi.
- Donanımdan soyutlanmış **VGA Metin Modu sürücüsü**.

## 🛠️ Derleme ve Çalıştırma
Projeyi derlemek ve QEMU emülatöründe çalıştırmak için Linux/WSL terminalinde şu komutları kullanabilirsiniz:

- `make` : Projeyi derler ve `disk.img` dosyasını oluşturur.
- `make run` : Projeyi derler ve QEMU üzerinde başlatır.
- `make debug` : QEMU'yu terminal üzerinden register okumaya uygun başlatır.
- `make clean` : Derlenmiş dosyaları temizler.

## 📚 Referanslar & Teşekkür
Bu proje geliştirilirken aşağıdaki kaynaktan yararlanılmıştır:
- **Kitap:** [Operating Systems: From 0 to 1](https://github.com/tuhdo/os01)
- **Yazar:** Tu Do Hoang ([@tuhdo](https://github.com/tuhdo))
- **PDF:** [Operating_Systems_From_0_to_1.pdf](https://github.com/tuhdo/os01/blob/master/Operating_Systems_From_0_to_1.pdf)

---

<a name="english"></a>
# Operating System Project 💻

A basic operating system kernel built from scratch for the x86 architecture, running in 32-bit Protected Mode.

## 🚀 Features
- **Custom 16-bit Bootloader** with BIOS disk reading capabilities.
- Global Descriptor Table (GDT) setup and transition to **32-Bit Protected Mode**.
- **Kernel** written entirely in C and compiled with `-m32`.
- Hardware-abstracted **VGA Text Mode driver**.

## 🛠️ Build & Run
To compile and run the project using the QEMU emulator on a Linux/WSL terminal, use the following commands:

- `make` : Builds the project and creates the `disk.img` file.
- `make run` : Builds and launches the OS in QEMU.
- `make debug` : Launches QEMU with the monitor active in the terminal for debugging.
- `make clean` : Cleans all compiled build files.

## 📚 References & Acknowledgments
This project is built by following and referencing:
- **Book:** [Operating Systems: From 0 to 1](https://github.com/tuhdo/os01)
- **Author:** Tu Do Hoang ([@tuhdo](https://github.com/tuhdo))
- **Resource:** [Operating_Systems_From_0_to_1.pdf](https://github.com/tuhdo/os01/blob/master/Operating_Systems_From_0_to_1.pdf)
# 🛡️ NetSentry-C

A lightweight Intrusion Detection System (IDS) written in C using **libpcap**.
This project captures network packets in real time and detects TCP SYN connections, forming the foundation for network monitoring and port scan detection.

---

## 🚀 Features

* 📡 Real-time packet capture using libpcap
* 🌐 Dynamic network interface selection
* 🧠 Layer parsing:

  * Ethernet (Layer 2)
  * IP (Layer 3)
  * TCP (Layer 4)
* 🔍 Detection of TCP SYN packets (new connection attempts)
* ⚠️ Basic filtering to ignore local traffic
* 🖥️ Live display of:

  * Source IP and port
  * Destination IP and port
  * IP version

---

## 🧪 Example Output

```
Operating System: Linux
Available interfaces:
1. wlan0
2. eth0
...

Select interface (1-2): 1
Listening on wlan0...

New external connection detected:
[IPv4] 192.168.1.10:54321 → 172.64.144.52:443
```

---

## 🛠️ Requirements

* Linux (recommended)
* GCC compiler
* libpcap

---

## 📦 Installation

### Install libpcap

```bash
sudo pacman -S libpcap   # Arch Linux
sudo apt install libpcap-dev   # Debian/Ubuntu
```

---

## ⚙️ Compilation

```bash
gcc networking.c -lpcap -o netsentry
```

---

## ▶️ Usage

```bash
sudo ./netsentry
```

> ⚠️ Root privileges are required to capture packets.

---

## 🧠 How It Works

1. Lists all available network interfaces
2. User selects an interface
3. Opens capture session with `pcap_open_live()`
4. Captures packets using `pcap_next()`
5. Parses packet layers manually:

   * Ethernet → IP → TCP
6. Detects SYN packets (`SYN=1, ACK=0`)
7. Displays connection details

---

## 🔐 Detection Logic

* Detects **new TCP connections**
* Filters out local machine traffic
* Focuses on external activity

---

## 🚧 Future Improvements

* 🚨 Port scan detection (multiple ports from same IP)
* 📊 Traffic statistics
* 🧾 Logging system
* 🌐 Web dashboard (admin panel)
* 🔍 Support for UDP / DNS analysis
* ⚡ Switch to `pcap_loop()` for better performance

---

## 📚 Technologies Used

* C programming language
* libpcap (packet capture library)
* Linux networking

---

## 👨‍💻 Author

* Your Name

---

## 📜 License

This project is for educational purposes.

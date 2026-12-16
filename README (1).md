# Deprem Acil Yardım Yönetim Sistemi (C++)

Deprem sonrası gelen **erzak (SUPPLY)** ve **kurtarma (RESCUE)** taleplerini kuyruklarda toplayan, bunları **aciliyet puanına** göre önceliklendirip **kapasite sınırlı ekiplere** atayan, kapasite aşıldığında atamayı **geri alan (rollback)** komut tabanlı bir C++ uygulaması.

Kuyruk ve yığın yapıları **STL kullanılmadan, dinamik dizilerle sıfırdan** yazılmıştır.

> Hacettepe Üniversitesi BBM203 dersi kapsamında bireysel olarak geliştirilmiştir.

---

## Öne Çıkanlar

- **Dairesel kuyruk (circular queue):** SUPPLY ve RESCUE talepleri için iki ayrı FIFO kuyruğu. Dolduğunda kapasite otomatik olarak büyür, kuyruğun ortasından ID ile silme desteklenir.
- **Yığın (stack):** her ekibin üstlendiği görevler bir yığında tutulur. Bu yapı rollback işlemini doğal olarak mümkün kılar.
- **Aciliyet tabanlı önceliklendirme:** her adımda iki kuyruğun önündeki talepler karşılaştırılır ve puanı yüksek olan seçilir. Eşitlikte kurtarma talebi önceliklidir.
- **Kapasite kontrolü ve rollback:** bir atama ekibin kapasitesini aşarsa, o göreve atanan tüm talepler türlerine göre ayrılıp, kendi içlerindeki sıra korunarak kuyruklarına geri gönderilir.
- **Bellek güvenliği:** örnek senaryo AddressSanitizer ve UndefinedBehaviorSanitizer ile hatasız çalışmaktadır.

---

## Puanlama Kuralları

| | Aciliyet puanı | İş yükü |
|---|---|---|
| **SUPPLY** | `aciliyet × 10 + min(miktar, 50)` | `miktar` |
| **RESCUE** | `aciliyet × 10 + kişi_sayısı × risk_çarpanı` | `kişi_sayısı × risk_çarpanı` |

Risk çarpanı: `HIGH = 3`, `MEDIUM = 2`, `LOW = 1`

---

## Komutlar

| Komut | Açıklama |
|---|---|
| `INIT_TEAMS <n>` | `n` ekip oluşturur (ID: 0 … n-1) |
| `SET_TEAM_CAPACITY <ekip> <kapasite>` | Ekibin taşıyabileceği en yüksek iş yükünü belirler |
| `ADD_SUPPLY <id> <şehir> <tür> <miktar> <aciliyet>` | SUPPLY kuyruğuna erzak talebi ekler |
| `ADD_RESCUE <id> <şehir> <kişi> <risk> <aciliyet>` | RESCUE kuyruğuna kurtarma talebi ekler |
| `REMOVE_REQUEST <id>` | Talebi bulunduğu kuyruktan siler |
| `HANDLE_EMERGENCY <ekip> <k>` | En acil `k` talebi ekibe atar. Kapasite aşılırsa rollback yapar |
| `DISPATCH_TEAM <ekip>` | Ekibi göreve gönderir ve yığınını boşaltır |
| `PRINT_QUEUES` | İki kuyruğu FIFO sırasıyla yazdırır |
| `PRINT_TEAM <ekip>` | Ekibin görev yığınını üstten alta yazdırır |
| `CLEAR` | Sistemi sıfırlar |

---

## Derleme ve Çalıştırma

**CMake ile:**
```bash
git clone https://github.com/ikranarin/BBM203-PA2.git
cd BBM203-PA2
cmake -S . -B build
cmake --build build
./build/quake_assist < examples/sample_input.txt
```

**Doğrudan g++ ile:**
```bash
g++ -std=c++11 -O2 *.cpp -o quake_assist
./quake_assist < examples/sample_input.txt
```

Program komutları standart girdiden satır satır okur.

---

## Örnek

[`examples/sample_input.txt`](examples/sample_input.txt) dosyasındaki senaryoda 3 ekip, 3 erzak ve 3 kurtarma talebi var.

**Başarılı atama:** Ekip 0'ın kapasitesi 150. En acil 3 talep sırayla bu ekibe atanıyor:
```
HANDLE_EMERGENCY 0 3
→ Team 0 assigned 3 requests (3 SUPPLY, 0 RESCUE), total workload 125.
```

**Rollback:** Ekip 1'in kapasitesi 30. Atanan talepler bu sınırı aşınca görev geri alınıyor ve talepler kuyruğa dönüyor:
```
HANDLE_EMERGENCY 1 3
→ Overload on Team 1: rolling back mission.
```

Tüm çıktı: [`examples/sample_output.txt`](examples/sample_output.txt)

---

## Proje Yapısı
```
BBM203-PA2/
├── main.cpp                      # Giriş noktası: stdin'den komut okur
├── QuakeAssistController.h/.cpp  # Komut ayrıştırma, önceliklendirme ve atama mantığı
├── RequestQueue.h/.cpp           # Dinamik dairesel kuyruk
├── MissionStack.h/.cpp           # Dinamik yığın
├── Team.h/.cpp                   # Ekip: kapasite, iş yükü, görev yığını, rollback
├── Request.h/.cpp                # Talep: aciliyet puanı ve iş yükü hesabı
├── examples/
│   ├── sample_input.txt
│   └── sample_output.txt
├── CMakeLists.txt
└── README.md
```

## Yazar
**İkra Narin Soran** — Hacettepe Üniversitesi Bilgisayar Mühendisliği
[GitHub](https://github.com/ikranarin) · [LinkedIn](https://www.linkedin.com/in/ikra-narin-soran-583341285)

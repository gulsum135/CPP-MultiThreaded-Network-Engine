# C++ Multi-Threaded Network Engine



## 🛠️ Teknik Altyapı ve Kabiliyetler
* **Asenkron Bağlantı Yönetimi:** `std::thread` kullanılarak her istemci bağlantısı ayrı bir iş parçacığında yönetilir; böylece sunucu ana kanalı asla bloklanmaz.
* **Thread Safety (Eşzamanlılık Güvenliği):** Paylaşılan kaynaklar ve sistem logları `std::mutex` mekanizması ile korunarak yarış durumları (race conditions) engellenmiştir.
* **Düşük Seviyeli Soket Programlama:** TCP/IP katmanında `socket`, `bind`, `listen` ve `accept` süreçleri manuel olarak yönetilerek ağ protokollerinin çalışma mantığı optimize edilmiştir.
* **Karşılıklı Veri Akışı:** Full-duplex iletişim mantığına uygun, kesintisiz ve çift yönlü veri iletimi sağlar.

## 📂 Proje Bileşenleri
* `server.cpp`: Çoklu thread yönetimi ve merkezi veri koordinasyonundan sorumlu çekirdek.
* `client.cpp`: Sunucuya uç birim olarak bağlanan ve veri paketlerini ileten terminal uygulaması.

## 🚀 Derleme ve Kullanım

Sistemi derlemek için C++11 veya üzeri bir standart ve pthread desteği gereklidir:

### Sunucu
```bash
g++ server.cpp -o server -lpthread
./server

g++ client.cpp -o client
./client

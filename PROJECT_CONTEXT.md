# PROJECT_CONTEXT — Đánh giá hiệu năng định tuyến đa đường với ECMP và WCMP trong mạng IP có dây bằng mô phỏng ns-3

## 1. Mục tiêu và trạng thái

Theo [AGENTS.md](AGENTS.md), trợ lý cập nhật tài liệu này ngay sau mỗi việc hoàn thành. Với công việc lập trình, trợ lý viết mã và hướng dẫn bằng tiếng Việt, người dùng tự biên dịch, chạy thử và gửi đầu ra để trợ lý kiểm tra. Đã cập nhật quy trình này trong AGENTS.md theo yêu cầu người dùng.

**Tên đề tài chính thức** · Đánh giá hiệu năng định tuyến đa đường với ECMP và WCMP trong mạng IP có dây bằng mô phỏng ns-3

**Ngôn ngữ báo cáo** · Tiếng Anh cho toàn bộ bản nộp. Tên tiếng Anh trên bìa là *Performance Evaluation of ECMP and WCMP Multipath Routing in Wired IP Networks Using ns-3*. Giữ tiếng Việt khi hướng dẫn nhóm.

**Phạm vi đánh giá.** Đề tài đo hiệu năng truyền dữ liệu của mạng khi dùng các phương pháp định tuyến khác nhau. Nhóm so sánh ECMP và WCMP theo luồng với đối chứng đơn đường. Các phép đo phản ánh chất lượng truyền tải và khả năng phục hồi thông lượng. Chi phí tính toán của thuật toán và thời gian hội tụ giao thức nằm ngoài phạm vi.

### Mục tiêu

**Câu hỏi nghiên cứu**

> Trong mạng IP có dây, việc chọn định tuyến đơn đường, ECMP hay WCMP ảnh hưởng thế nào đến hiệu năng đầu cuối khi tải hoặc cấu hình đường đi thay đổi và đến khả năng phục hồi thông lượng sau sự cố liên kết?

| Câu hỏi nghiên cứu | Kịch bản | Cách đánh giá |
|---|---|---|
| **RQ1** · Khi tải tăng, thông lượng IP, độ trễ, PDR và jitter của ECMP và WCMP thay đổi thế nào so với định tuyến đơn đường? | S1 | So sánh bốn chỉ số đầu cuối theo tải, xác định mức đầu tiên quan sát thấy mất gói. |
| **RQ2** · Khi cấu hình đường đi thay đổi, hiệu năng của ECMP và WCMP khác nhau ra sao và cách chọn tuyến theo luồng giải thích được gì? | S2, S3 | So sánh cùng bốn chỉ số trong từng cấu hình, dùng PTD, JFI và MLU để giải thích. |
| **RQ3** · Sau sự cố liên kết, mỗi phương pháp chuyển tuyến và phục hồi thông lượng như thế nào? | S4 | Đọc thông lượng theo thời gian, PDR theo pha, RT và số lượt theo trạng thái. Kiểm tra tuyến sau thông báo lỗi. |

- Ngôn ngữ mô phỏng: C++; phân tích dữ liệu: Python.
- Mô hình đã duyệt là mạng IP có dây với liên kết point-to-point.
- Đã cài và chạy thử ns-3.45 trên Ubuntu 22.04.5 LTS. Đã kiểm tra môi trường Python và vẽ thử biểu đồ (mục 2).
- Khi rà soát mã, đã chạy `./ns3 build multipath-routing` thành công (không cần biên dịch lại) và chạy Dijkstra 5 Mbps trong thư mục tạm. Cả CSV và XML trùng từng byte với `results/check`. Mỗi hop P1 truyền 59.205 gói, P2 và P3 đều 0. Throughput IP 5,136797 Mbps, Delay 17,5296 ms, PDR 100%, Jitter 0 ms. Chưa chạy lại 15 Mbps trong lần rà soát này.
- Ưu tiên công cụ tối thiểu, không cài thành phần không cần thiết.

### Trạng thái phê duyệt

- Đã chốt hướng A và tên đề tài trên cho toàn bộ dự án, báo cáo và bài thuyết trình. Nhóm đánh giá các phương pháp định tuyến đa đường (multipath routing) có sẵn bằng mô phỏng ns-3. Không yêu cầu đề xuất thuật toán mới hay mô phỏng OSPF/BGP.
- Đã duyệt kế hoạch, gồm công cụ, cấu hình ban đầu, ECMP theo luồng, 8 tiêu chí, 4 kịch bản và lộ trình.
- Đã duyệt quy ước xác định thời điểm phục hồi ở mục 6.
- So sánh ECMP và WCMP theo luồng, dùng Dijkstra đơn đường làm đối chứng. Chỉ xét S1–S4 với 120 luồng UDP cùng tốc độ, chi phí 1 mỗi liên kết và độ trễ thông báo lỗi 100 ms ở S4. Giữ nguyên 28 cấu hình, 8 chỉ số và cách tổng hợp hiện có.
- Mỗi kịch bản dùng một lệnh C++ để so sánh ba phương pháp. S1–S4 đã đủ 28/28 cấu hình, 1.148 lượt. Đã bàn giao [dữ liệu](analysis/main/), [biểu đồ](figures/main/flows-120/) và [hướng dẫn viết báo cáo](REPORT_PROMPT.md) trên GitHub. Xem [độ phủ](analysis/main/coverage.csv) và kết quả đối chiếu ở mục 11. Không dùng kết quả kiểm thử cũ ở 5 và 15 Mbps để viết phần kết quả.

## 2. Công cụ

| Công cụ | Vai trò |
|---|---|
| ns-3 (C++) | Topology, định tuyến, mô phỏng |
| FlowMonitor | Thống kê luồng IP đầu cuối |
| Tracing System + Custom Statistics | Thống kê đường đi, liên kết và phục hồi |
| Python | Kiểm tra, tổng hợp và phân tích kết quả sau khi chạy mô phỏng thủ công |
| NumPy | Tính toán thống kê |
| Pandas | Tổng hợp dữ liệu |
| Matplotlib | Vẽ biểu đồ |

FlowMonitor và Tracing System có sẵn trong ns-3; Custom Statistics là code tự viết. Không cần NetAnim, Wireshark, Gnuplot, SciPy hoặc Python bindings của ns-3 ở giai đoạn đầu.

### Môi trường đã kiểm tra trên máy
- Đã đối chiếu thư mục dự án sau refactor. Có tệp chính C++, 8 header kể cả `scenario.h`, 2 chương trình Python, `/usr/bin/make`, `/usr/bin/g++` và thư viện ns-3.45 dạng `libns3.45-*-default.so` trong `~/ns3/ns-3-dev/build/lib`. Tệp `results/check/summary.csv` thuộc bản cũ. Trạng thái S1 nằm ở mục 11.
- Kiểm tra lại trước triển khai: VERSION = 3.45, Python 3.10.12 import thành công NumPy, Pandas, Matplotlib. Tính năng show version bị tắt. Đã biên dịch mô phỏng 8 nút.

- G++ 11.4.0, CMake 3.22.1 và Ninja 1.13.2.
- Python 3.10.12 trong `~/ns3-env` dùng lại NumPy 2.2.5 và Pandas 2.2.3 qua `--system-site-packages`. Ninja và Matplotlib 3.10.9 được cài trong môi trường này vì phiên làm việc chặn sudo. Đã xuất thử biểu đồ PNG thành công.
- Mã nguồn ns-3.45 từ tệp nén theo tag trên GitLab nằm ở `~/ns3/ns-3-dev`. Đã bật examples và tests, chọn applications, flow-monitor, point-to-point, internet cùng các phụ thuộc. Đã biên dịch FlowMonitor và chạy thành công hai ví dụ bên dưới. Ví dụ `first` gửi và nhận lại 1024 byte qua UDP. Chưa chạy toàn bộ bộ kiểm thử.

Để dùng lại môi trường và chạy thử trong Bash, thực hiện các lệnh sau.

```bash
source ~/ns3-env/bin/activate
cd ~/ns3/ns-3-dev
./ns3 run hello-simulator --no-build
./ns3 run first --no-build
```

### Hướng dẫn tham khảo khi cài mới trên Ubuntu/Debian

```bash
cat /etc/os-release
sudo apt update
sudo apt install -y build-essential git cmake ninja-build python3 python3-pip python3-venv
mkdir -p ~/ns3
cd ~/ns3
git clone --branch ns-3.45 --depth 1 https://gitlab.com/nsnam/ns-3-dev.git
cd ns-3-dev
./ns3 configure --enable-examples --enable-tests
./ns3 build
./ns3 run hello-simulator
./ns3 run first
```

Nếu thiếu RAM, dùng `./ns3 build -j 2`. Kiểm tra yêu cầu phiên bản compiler/CMake của ns-3 trước khi build. Không chạy ns-3 bằng sudo.

```bash
# Sau khi clone dự án theo mục 1 của README.md
cd "$HOME/Documents/data comm"
python3 -m venv ~/ns3-env
source ~/ns3-env/bin/activate
python3 -m pip install -r requirements.txt
```

## 3. Định tuyến đa đường và đối chứng đơn đường

Cả ba cấu hình dùng Dijkstra từ đích D để tính khoảng cách ngắn nhất và xác định các nhánh đủ điều kiện tại nguồn S. Chúng khác nhau ở bước chọn tuyến cho từng luồng. Trong bảng kết quả, nhãn `Dijkstra` chỉ cấu hình đơn đường.

| Cấu hình | Quy tắc chọn tuyến tại S |
|---|---|
| Dijkstra đơn đường | Chọn đường có ID nhỏ nhất trong tập đường ngắn nhất cho mọi luồng. |
| ECMP | Chia đều miền băm cho các đường ngắn nhất. |
| WCMP | Chia miền băm theo dung lượng nút thắt từng đường. Ở S3-H2, tỷ lệ là 1:2:3. |

**Định nghĩa cân bằng tải.** Với tốc độ lưu lượng được phân vào nhánh $i$ là $L_i$ và dung lượng nút thắt là $C_i$, tải cân bằng khi các tỷ số $L_i/C_i$ xấp xỉ nhau. Trọng số không tự thay đổi theo mức nghẽn. Hai phương pháp chia lại miền băm khi nguồn cập nhật tập đường khả dụng.

### Quy tắc chọn đường đã chốt

Dùng WCMP (Weighted Cost Multipath) có sẵn trong tài liệu nghiên cứu. Cách gán trọng số dưới đây dành cho topology các nhánh độc lập của nhóm.

- Mỗi liên kết đang hoạt động có chi phí 1. Tập đường ngắn nhất gồm các đường còn hoạt động có ít chặng nhất, sắp theo ID tăng dần.
- Tại S, dùng cùng hàm hash 5-tuple và cùng seed cho hai thuật toán đa đường. Chuẩn hóa hash về [0,1), chọn đường theo khoảng trọng số tích lũy. ECMP dùng trọng số bằng nhau. WCMP dùng dung lượng nhỏ nhất trên mỗi nhánh, chia cho tổng dung lượng các nhánh đủ điều kiện.
- Đổi seed của hash giữa 20 run độc lập và ghép cặp cùng seed giữa ECMP và WCMP. Khi dung lượng bằng nhau, ánh xạ từng flow phải trùng nhau.
- Khi S nhận thông báo lỗi ở S4, Dijkstra chọn lại đường, ECMP và WCMP tính lại các khoảng hash trên tập đường còn hoạt động. Giữ nguyên seed trong suốt run.

## 4. Topology khởi đầu

8 node, 3 đường độc lập về liên kết và node trung gian:

```text
      +-- R1 -- R2 --+
      |             |
S ----+-- R3 -- R4 --+---- D
      |             |
      +-- R5 -- R6 --+
```

Mỗi nhánh là một chuỗi 3 liên kết riêng từ S đến D; các dấu + chỉ minh họa điểm phân nhánh, không phải node hay liên kết chung bổ sung.

- Path 1: S → R1 → R2 → D
- Path 2: S → R3 → R4 → D
- Path 3: S → R5 → R6 → D

## 5. Tham số mô phỏng chung (đã duyệt)

| Tham số | Giá trị |
|---|---|
| Loại mạng | Wired, Point-to-Point |
| Số node / số đường | 8 / 3 |
| Băng thông mỗi link | 10 Mbps khi kiểm tra ban đầu, theo từng nhánh ở mục 7 khi chạy thực nghiệm |
| Độ trễ mỗi link | 5 ms |
| Giao thức vận chuyển | UDP |
| Kích thước payload ứng dụng | 1024 byte |
| Hàng đợi | DropTail, 100 packets |
| Thời gian mô phỏng | 100 s |
| Thời gian ứng dụng | 1–98 s |
| Số flow | 120, phân biệt bằng port |
| Số lần chạy | 20 run độc lập nếu có yếu tố ngẫu nhiên |

Tổng tải được chia đều cho 120 luồng UDP trong cả bốn kịch bản. Giữ nguyên địa chỉ đích logic và cách tạo luồng giữa các phương pháp. Tiêu đề giao thức làm giảm tải ứng dụng tối đa so với tốc độ danh định của liên kết. Hai giây cuối dành cho các gói đang truyền.

## 6. Bộ 8 tiêu chí đánh giá

So sánh thông lượng IP, độ trễ, PDR và jitter của ba cấu hình trước. Dùng PTD, JFI và MLU để giải thích vai trò của cách chọn tuyến và vị trí nghẽn. Khi có sự cố, đánh giá khả năng phục hồi bằng thông lượng theo thời gian, PDR sau cập nhật, RT và số lượt theo từng trạng thái.

| Metric | Ý nghĩa | Đơn vị | Công cụ |
|---|---|---|---|
| Aggregate Throughput | Tổng thông lượng IP nhận được | Mbps | FlowMonitor |
| End-to-End Delay | Độ trễ đầu cuối trung bình | ms | FlowMonitor |
| Packet Delivery Ratio (PDR) | Tỷ lệ giao gói thành công | % | FlowMonitor |
| Jitter | Biến thiên độ trễ trung bình | ms | FlowMonitor |
| Jain's Fairness Index (JFI) | Cân bằng tải giữa các đường | 0–1 | Path Tracing |
| Path Traffic Distribution (PTD) | Tỷ trọng lưu lượng trên từng đường | % | Path Tracing |
| Maximum Link Utilization (MLU) | Mức sử dụng link cao nhất | % | Link Tracing |
| Recovery Time (RT) | Thời gian phục hồi sau lỗi | ms | Event Logging + Tracing |

Không chọn PLR riêng vì PLR = 100% − PDR nếu cùng tập gói và quy ước đo. Routing Overhead, Packet Reordering, Hop Count, Path Overlap, P95/P99 chỉ bổ sung nếu mục tiêu nghiên cứu đòi hỏi.

### Công thức và quy ước đo

Với tập flow dữ liệu mục tiêu F, khoảng đo chung T (giây):

- Aggregate Throughput = 8 × sum(rxBytes) / (T × 10^6), Mbps. Dùng cùng cửa sổ đo và bộ đếm tương ứng cho mọi thuật toán; rxBytes của FlowMonitor tính cả IP header, không phải application goodput.
- Delay = 1000 × sum(delaySum_seconds) / sum(rxPackets), ms.
- PDR = 100 × sum(rxPackets) / sum(txPackets), %.
- Jitter = 1000 × sum(jitterSum_seconds) / sum(max(rxPackets_i − 1, 0)), ms.
- JFI = (sum(x_i))² / (n × sum(x_i²)), với x_i = B_i/C_i trên cùng khoảng đo. Tính cả đường khả dụng không nhận tải. Ở S4, pha sau thông báo chỉ xét P2 và P3. Không xác định khi mọi tải bằng 0.
- PTD_i = 100 × B_i / sum(B_j); B_i là byte dữ liệu được phân vào path i, đếm một lần tại điểm chọn đường. Không cộng byte trên mọi hop vì sẽ đếm trùng.
- U_l = 100 × thời gian bận của chiều truyền l trong cửa sổ đo / độ dài cửa sổ. MLU = max(U_l). Đọc MLU cùng PDR và thông lượng. Tải phân vào đường có thể vượt dung lượng, còn MLU tối đa là 100%.
- RT = 1000 × (t_restored − t_failure), tính bằng ms khi hai mốc thời gian tính bằng giây.

### Quy tắc xác định thời điểm phục hồi (đã duyệt)

1. Với từng thuật toán trong từng lần chạy, lấy thông lượng IP nhận được trung bình trong 10 giây ngay trước lỗi làm mốc. Khi lỗi xảy ra ở giây 50, khoảng tham chiếu là [40 s, 50 s).
2. Từ lúc xảy ra lỗi, đo thông lượng theo các khoảng 100 ms liên tiếp, không chồng lấn. Mỗi khoảng phải đạt ít nhất 90% mốc tham chiếu để được tính là đạt. Nếu một khoảng dưới ngưỡng, đếm lại từ đầu.
3. Xác nhận phục hồi khi có 3 khoảng đạt liên tiếp (300 ms). Lấy t_restored là thời điểm bắt đầu khoảng đầu tiên của chuỗi đạt này.
4. Nếu hết mô phỏng mà chưa phục hồi, ghi RT là N/A và trạng thái timeout. Ghi nhận riêng trường hợp không có gián đoạn. Nếu mốc tham chiếu bằng 0, ghi RT là N/A.


Khi mẫu số bằng 0, ghi N/A. So sánh thông lượng và PDR cùng độ trễ và jitter để nhận diện các đánh đổi. JFI gần 1 cho biết tỷ lệ tải trên dung lượng giữa các đường gần nhau. Đối chiếu PTD với dung lượng từng nhánh và đọc MLU ở cùng tải phục vụ. Đánh giá RT cùng số lượt phục hồi và thông lượng trước, sau lỗi.

### Thu thập bằng FlowMonitor

```cpp
#include "ns3/flow-monitor-module.h"
// Sau khi cấu hình mạng, trước Simulator::Run():
FlowMonitorHelper flowHelper;
Ptr<FlowMonitor> monitor = flowHelper.InstallAll();
// ... cấu hình thời gian dừng ...
Simulator::Run();
monitor->CheckForLostPackets();
monitor->SerializeToXmlFile("results.xml", true, true);
Simulator::Destroy();
```

Lọc flow ứng dụng mục tiêu bằng classifier 5-tuple; không cộng nhầm lưu lượng điều khiển. FlowMonitor không phân biệt các path của cùng một 5-tuple. Cần trace tại điểm chọn path hoặc gắn path ID bằng packet tag, trace byte trên từng link, lấy mẫu bộ đếm định kỳ để có biểu đồ thời gian. Không giả định FlowMonitor đo trực tiếp routing overhead hay mức chiếm dụng vật lý.

## 7. Bốn kịch bản thực nghiệm đã chốt

Mỗi cấu hình chạy cả Dijkstra, ECMP và WCMP. Các dãy dung lượng dưới đây tính bằng Mbps theo thứ tự P1, P2, … và áp dụng cho cả 3 link trên từng nhánh. Mặc định mỗi link có delay 5 ms và cost 1, kể cả khi dung lượng khác nhau. Tải là tổng tốc độ payload UDP. Các giá trị kỳ vọng dưới đây giả định chia tải đúng tỷ lệ, bỏ qua overhead và sai lệch hash. Đã có số đo cho toàn bộ ma trận ở mục 11.

### S1 — Traffic Load Variation

- Đánh giá khả năng chịu tải với 3 path 10/20/30 Mbps. Tăng tải từ 5 đến 70 Mbps, bước 5 Mbps (14 mức).
- Theo dõi Throughput, Delay, PDR, Jitter và MLU. Tìm mức tải đầu tiên quan sát thấy mất gói, các dấu hiệu nghẽn và thông lượng IP cao nhất đo được. Với phân phối lý tưởng, P1 đạt dung lượng danh định khi tổng tải ECMP đạt 30 Mbps. Với WCMP, cả ba nhánh cùng đạt giới hạn ở 60 Mbps.

### S2 — Path Configuration Variation

Giữ tải 45 Mbps, tổng dung lượng 60 Mbps và tỷ lệ lớn nhất/nhỏ nhất bằng 3. Với k nhánh độc lập, dùng 2 + 2k node.

| Số path | Số node | Dung lượng từng nhánh (Mbps) |
|---:|---:|---|
| 2 | 6 | 15/45 |
| 3 | 8 | 10/20/30 |
| 4 | 10 | 7,5/12,5/17,5/22,5 |
| 5 | 12 | 6/9/12/15/18 |

So sánh thông lượng, độ trễ, PDR và jitter trong từng cấu hình. Dùng PTD, JFI và MLU để giải thích khác biệt giữa các phương pháp. Số đường và dung lượng từng nhánh thay đổi đồng thời nên chưa tách được ảnh hưởng riêng của số đường.

### S3 — Bandwidth Heterogeneity Variation

**Thí nghiệm trọng tâm của RQ2.** Giữ 3 đường, tổng dung lượng 60 Mbps và tải 45 Mbps. So sánh thông lượng, độ trễ, PDR và jitter của ba cấu hình định tuyến khi thay đổi chênh lệch dung lượng. Giải thích kết quả bằng PTD thực đo so với tỷ trọng dung lượng lý tưởng $100C_i/\sum_j C_j$ (%), JFI chuẩn hóa và MLU.

| Cấu hình | P1 | P2 | P3 | Max/Min |
|---|---:|---:|---:|---:|
| H0 | 20 | 20 | 20 | 1 |
| H1 | 15 | 20 | 25 | 1,67 |
| H2 | 10 | 20 | 30 | 3 |
| H3 | 5 | 20 | 35 | 7 |
| H4 | 5 | 10 | 45 | 9 |

- Với H2, mốc lý tưởng trên P1, P2, P3 lần lượt là 16,67%, 33,33% và 50,00%. Đây là các tỷ lệ tính từ dung lượng, tách biệt với PTD thực đo của cả ECMP và WCMP.
- H0 là đối chứng để kiểm tra ánh xạ ECMP và WCMP trùng nhau. Ở H2, tải kỳ vọng tại S là 15/15/15 Mbps với ECMP và 7,5/15/22,5 Mbps với WCMP. Đo PTD trước khi mất gói và tính JFI trên tải phân vào từng nhánh chia cho dung lượng.
- Thử nghiệm bổ sung H2-delay dùng delay 5/10/15 ms mỗi link lần lượt trên P1/P2/P3. So với H2 để đánh giá Throughput, Delay và Jitter. Tách kết quả khỏi chuỗi H0–H4.

### S4 — Chuyển tuyến và phục hồi thông lượng sau sự cố liên kết

Dùng 3 path 10/10/30 Mbps, chạy 100 s. Vô hiệu hóa hai chiều link R1–R2 của P1 tại t = 50 s và giữ lỗi đến cuối run. Mô phỏng thông báo lỗi tới S sau 100 ms (t = 50,1 s) cho cả ba thuật toán. Không cập nhật tuyến sớm. Kiểm tra link lỗi ngừng truyền và S ngừng gán flow cho P1 sau thông báo.

| Tải (Mbps) | Mục đích |
|---:|---|
| 8 | Kiểm tra phục hồi khi ngay cả đường đơn cũng đủ dung lượng |
| 15 | Kiểm tra phục hồi đa đường ở tải thấp |
| 30 | Đánh giá phân phối lại tải khi hai đường còn lại đủ tổng dung lượng |
| 45 | Đánh giá quá tải khi tổng dung lượng còn lại chỉ đạt 40 Mbps |

- Ở tải 30 Mbps, ECMP dự kiến chuyển từ 10/10/10 sang 0/15/15 Mbps, WCMP từ 6/6/18 sang 0/7,5/22,5 Mbps. ECMP có thể timeout nếu thông lượng sau lỗi không đạt 90% mốc trước lỗi.
- Đối chiếu PTD, JFI, MLU và PDR ở ba pha trước lỗi (`pre`), chờ thông báo (`gap`) và sau cập nhật (`post`). Đánh giá khả năng phục hồi qua thông lượng theo thời gian và RT theo mục 6. Báo cáo riêng các lượt chưa phục hồi, không gián đoạn và thiếu mốc. Đối chiếu RT với thông lượng tuyệt đối vì mỗi thuật toán dùng mốc riêng. Độ trễ thông báo cố định không phản ánh tốc độ phát hiện lỗi của giao thức.

## 8. Hình minh họa và biểu đồ báo cáo

Ba hình minh họa dự kiến gồm sơ đồ mạng 8 nút, cách chia miền băm của ECMP và WCMP ở H2, và diễn biến ba pha của S4. Ghi rõ các tỷ lệ minh họa là lý thuyết. Bảng sau liệt kê các biểu đồ chính từ dữ liệu thực nghiệm.

| Kịch bản | Trục X | Trục Y | Dạng |
|---|---|---|---|
| S1 | Tổng tải | Throughput, Delay, PDR, Jitter, MLU | Đường |
| S2 | Số đường kèm cấu hình dung lượng | Throughput, JFI, MLU, PDR | Đường |
| S3 | H0–H4 | Throughput, JFI, MLU, PDR | Đường |
| S2, S3 | Path ID | PTD theo cấu hình | Cột nhóm |
| S4 | Thời gian mô phỏng | Throughput theo mức tải, đánh dấu lỗi và thông báo | Đường |
| S4 | Tổng tải | RT, PDR, MLU | Cột nhóm |
| S4 | Path ID | PTD trước lỗi và sau thông báo theo mức tải | Cột nhóm |

**Bổ sung khi viết báo cáo.** Trình bày bốn chỉ số đầu cuối của S2 và S3 bằng bảng từ `compare.csv` và `metrics.csv` khi thiếu biểu đồ độ trễ hoặc jitter. Biểu đồ PTD mặc định của S3 chưa có cột lý tưởng. Với H2, dùng mốc ở mục 7 và hai cột PTD thực đo từ `distribution.csv` (pha `all`, cột `share_pct`). Với S4, đọc thêm pha `gap` từ `distribution.csv` và `phase_metrics.csv` để bổ sung cho hình trước và sau thông báo. Không cần chạy lại mô phỏng.

So sánh ECMP và WCMP cùng điều kiện, dùng Dijkstra đơn đường làm đối chứng. Thêm khoảng tin cậy 95% cho các run độc lập, không tạo khoảng tin cậy giả cho kết quả tất định. Ghi số run timeout và không gián đoạn bên cạnh RT, không thay timeout bằng 0.

## 9. Quy trình và tổ chức mã nguồn

```text
Topology + Algorithms + Scenarios (ns-3/C++)
  -> FlowMonitor + Path/Link Tracing + Event Logging
  -> CSV/XML
  -> Python + Pandas + NumPy
  -> Matplotlib
  -> So sánh và kết luận
```

Mã chính nằm trong dự án. Đã thêm `Makefile` để biên dịch tại chỗ bằng `make`. Tệp thực thi là `./simulation`. Makefile chỉ liên kết với thư viện ns-3.45 đã có, không sao chép mã hay chạy mô phỏng. Bản sao cũ trong scratch của ns-3 không tham gia quy trình này.

```text
scratch/multipath-routing.cc        Chạy đơn hoặc điều phối toàn kịch bản rồi gọi Python
scratch/multipath/
    scenario.h                      Lập kế hoạch, tạo thư mục và kiểm tra khi tiếp tục
    experiment.h                    Tham số và cấu hình kịch bản
    routing.h                       Dijkstra, hash, ECMP, WCMP
    network.h                       Topology, UDP, vô hiệu hóa link
    traces.h                        Bộ đếm, cửa sổ và sự kiện S4
    recovery.h                      Ngưỡng thông lượng và RT
    flow-statistics.h               FlowMonitor, kiểm tra chéo, XML
    report.h                        Tổng hợp theo pha và ghi CSV
scripts/analyze_results.py          Đọc, đối chiếu và tổng hợp
scripts/plot_results.py             Xuất PNG
```

Mỗi lần chạy tạo một thư mục mới với `summary.csv`, `mapping.csv`, `paths.csv`, `links.csv`, `phases.csv`, `timeseries.csv`, `events.csv` và `flows.xml`. Khóa CSV gồm scenario, config_id, algorithm, seed, run, flows, num_paths và load_mbps.

- PTD đếm byte IP tại S trước hàng đợi. JFI dùng byte chia dung lượng. S4 có `all` [1,98), `pre` [1,50), `gap` [50,50.1), `post` [50.1,98). PDR theo thời điểm phát của gói, tính cả gói nhận trong 2 s chờ. JFI tổng thể và trước thông báo tính cả 3 đường. Sau thông báo chỉ xét P2, P3. Đọc JFI từng pha khi đánh giá chuyển tuyến.
- MLU lấy giá trị lớn nhất theo từng chiều từng link. Byte là kích thước khung bắt đầu truyền trong cửa sổ. Thời gian bận tính phần thời gian phát khung nằm trong cửa sổ, kể cả khung vắt qua biên. Pha lỗi ngắt IPv4 hai đầu và xóa hàng đợi R1–R2, kiểm tra không có khung mới bắt đầu truyền sau 50 s.
- Chuỗi thời gian dùng byte IP tại D trong từng 100 ms, nhãn là đầu khoảng. Nếu 3 khoảng đầu đạt ngưỡng thì ghi `uninterrupted`, RT 0 theo độ phân giải đo. Các trường hợp `timeout` và `no_baseline` để N/A. Python tính RT trung bình riêng cho `recovered`, báo số lần của từng trạng thái.
- Mặc định `--run=N` đặt seed bằng N nếu không truyền seed riêng. Dùng một lần Dijkstra và 20 cặp ECMP/WCMP cho mỗi cấu hình có 120 flow. Tự kiểm tra độ phủ riêng cho kịch bản được chạy. Khi phân tích chung cả bộ, bảng coverage kiểm tra 28 cấu hình gồm H2-delay. Không trộn các bản mã khác nhau trong cùng tập dữ liệu.

## 10. Nguyên tắc so sánh công bằng

- Cùng topology, traffic, kích thước gói, thời gian, hàng đợi, tập seed/run và cửa sổ đo cho mỗi điều kiện.
- Chỉ thay đổi yếu tố đang khảo sát; ghi rõ các biến thay đổi đồng thời.
- Định nghĩa rõ cost, cơ chế chọn path, phát hiện lỗi, cập nhật tuyến và các giả định của baseline.
- Kiểm tra kết quả bằng các trường hợp đơn giản trước khi chạy hàng loạt: một path, tải thấp, tải vượt dung lượng, phân phối path và sự cố.
- Dùng cùng quy ước đo cho mọi thuật toán; báo cáo trung bình và độ bất định khi phù hợp.
- Không dùng số liệu minh họa làm kết quả thực nghiệm.

## 11. Tiến độ và kiểm tra

**IntelliSense trong VS Code.** Ảnh người dùng gửi cho thấy hai thông báo cùng liên quan đến `#include "ns3/core-module.h"` ở dòng 3 của `scratch/multipath/experiment.h` (C/C++ 1696). Đã tạo `.vscode/c_cpp_properties.json` cục bộ (Git bỏ qua), dùng `/usr/bin/g++`, C++20, ba macro ns-3 và đường dẫn `${env:HOME}/ns3/ns-3-dev/build/include` theo cấu hình mặc định của Makefile. Đã đọc lại cấu hình và xác nhận cả sáu header module được dùng đều có trên máy. Giữ nguyên chẩn đoán lỗi, mã nguồn và Makefile. Không biên dịch hay chạy mô phỏng. Chờ người dùng mở lại `experiment.h` trong thư mục dự án và kiểm tra bảng Problems sau khi IntelliSense cập nhật.

1. **Đã hoàn thành.** Kiểm tra bản phân phối Linux, phiên bản ns-3, Python và các thư viện cần thiết.
2. **Đã hoàn thành.** Tạo topology 8 node, 3 path trong scratch; chạy UDP trên một đường với Dijkstra.
3. **Đã hoàn thành.** Tích hợp FlowMonitor, kiểm tra 4 metric cơ bản và xuất CSV/XML.
4. **Đã hoàn thành.** ECMP theo luồng.
5. **Đã triển khai.** WCMP theo luồng, đã kiểm tra H0 và chạy thử H2.
6. **Đã triển khai.** Path/link tracing, event logging và 4 metric đặc trưng.
7. **Đã có kết quả C++ cho cả bốn kịch bản.** Mỗi lệnh `./simulation --scenario=S1` (hoặc S2, S3, S4) lập `plan.csv`, chạy Dijkstra một lần và 20 cặp ECMP/WCMP cùng seed cho mỗi cấu hình. Tổng cộng 28 cấu hình kể cả H2-delay, 1.148 lượt. Sau từng lượt, gọi `Simulator::Destroy()` và chuyển thư mục tạm sang `results/main/<kịch bản>/runs/`. Dùng `--resume` với cùng bản mã và kế hoạch để tiếp tục. Vẫn có thể chỉ định `--algorithm` cho một lượt riêng. Đã đọc mã đối chiếu với ma trận ở mục 7.
8. **Đã có bảng từng kịch bản, bảng tổng hợp chung và biểu đồ cho S1–S4.** Sau lượt cuối, C++ gọi `python3 scripts/analyze_results.py` với `--scenario`. Python kiểm tra khóa từng lượt với `plan.csv`, độ phủ và số liệu rồi xuất `comparison/compare.csv` có ba cột thuật toán, cùng bảng chi tiết và khoảng tin cậy. Bỏ qua thư mục tạm khi phân tích chung. Đã rà soát cách truyền tham số và cột CSV bằng cách đọc mã. Đã đối chiếu các bảng dưới đây. Vẽ PNG là bước riêng.

### Kết quả trong quá trình triển khai

Các số đo dưới đây lấy trước refactor. Đã cập nhật [README.md](README.md) theo quy trình một lệnh cho mỗi kịch bản, gồm cách biên dịch, tiếp tục khi bị ngắt, đọc bảng, kiểm tra riêng và vẽ biểu đồ. Số lượt dự kiến lần lượt là 574, 164, 246 và 164 cho S1–S4.

| Thứ tự | Trạng thái triển khai và kiểm tra |
|---|---|
| 4a | Đã cấu hình số nhánh, tốc độ, delay và tính khoảng cách Dijkstra từ D, cài tuyến cho từng nhánh. Build thành công sau khi đổi tên kiểu Config để tránh trùng ns3::Config. Chạy lại 5 Mbps khớp 59.205 gói nhận, 5,136797 Mbps, PDR 100%, Delay 17,5296 ms, Jitter 0 ms. |
| 4b | Đã cố định IP/port, chọn tuyến theo hash 5-tuple tại S, kiểm tra byte IP từng flow với FlowMonitor. ECMP 5 Mbps seed 1 chia 45/32/43 flow, nhận đủ 59.205 gói. |
| 5 | Đã triển khai WCMP theo dung lượng. S3-H0 seed 1 có cả mapping và XML trùng từng byte với ECMP, S3-H2 WCMP cho 25/31/64 flow. Chưa đo đủ 20 seed để kết luận về tỷ lệ. |
| 6 | Đã tích hợp PTD, JFI, MLU, RT, trace, log và CSV. Bản trước refactor chạy 5 Mbps có JFI 1/3, MLU 51,4649%. S4 Dijkstra 8 Mbps RT 200 ms. S4 seed 1 ở 30 Mbps ECMP 400 ms, WCMP 100 ms. Chưa thử timeout. Từ đây người dùng tự chạy, trợ lý hướng dẫn và đọc kết quả. |
| 7 | Đã viết cấu hình S1–S4, H2-delay, lỗi hai chiều 50 s và thông báo 50,1 s. Trước refactor đã chạy một số cấu hình S3 và S4, chưa chạy S1, S2 hay đủ ma trận. |
| 8 | Đã viết scripts/analyze_results.py và scripts/plot_results.py. Đối chiếu byte, MLU, JFI, PTD, RT, cặp seed, H0 và xuất bảng độ phủ, khoảng tin cậy Student 95%, biểu đồ S1–S4, H2-delay và vùng quanh sự cố. Xem phần đối chiếu bộ chính bên dưới. |


**Refactor.** Đã tách phần cấu hình, chọn đường, mạng, trace, RT, FlowMonitor và báo cáo thành 7 header, sau đó thêm header thứ 8 để lập kế hoạch chạy theo kịch bản. Các lần chạy trong bảng trên thuộc bản trước refactor.

**Chế độ chạy.** Đã rà soát tĩnh lời gọi ns-3.45, vòng đời mô phỏng và chế độ chạy đơn. Với S1–S4, các tùy chọn riêng của một lượt như `--run=1` đòi hỏi `--algorithm` để tránh khởi động cả kịch bản ngoài ý muốn. Không mở thêm tiến trình ghi cùng thư mục.

**Tiến độ S1–S4.** S1 đủ 14 cấu hình (574 lượt), S2 đủ 4 (164), S3 đủ 6 kể cả H2-delay (246), S4 đủ 4 (164). Cả 28 dòng trong `coverage.csv` đều có 120 luồng, 1 lượt Dijkstra, 20 lượt ECMP, 20 lượt WCMP, `paired=True` và `complete=True`. Khóa của 1.148 dòng trong `runs.csv` khớp bốn tệp kế hoạch. Với mỗi loại tệp đầu ra gốc ở mục 9, có 1.148 tệp trên máy. Cả 7 bảng chung khớp các dòng dữ liệu trong bảng từng kịch bản sau khi sắp xếp. Có 45 PNG kích thước 1.600 × 928 pixel.

**Xác nhận từ người dùng.** Đã đối chiếu bảng độ phủ người dùng gửi với `analysis/main/coverage.csv` và số dòng `runs.csv`. Đủ 28/28 cấu hình và 1.148 lượt. Người dùng xác nhận đã vẽ xong, có đủ 45 tên tệp PNG trong `figures/main/flows-120/`. Chuyển sang phân tích phần IV từ các bảng và hình có sẵn.

**Đọc sơ bộ S4.** Trong `compare.csv`, PTD của P1 sau thông báo bằng 0% cho cả ba thuật toán ở cả bốn mức tải. Tại 30 Mbps, ECMP phục hồi 4/20 lượt, WCMP 20/20. Tại 45 Mbps, ECMP phục hồi 17/20 lượt, WCMP 4/20, các lượt còn lại timeout. Mốc trước lỗi trung bình tương ứng là 35,24 và 45,30 Mbps. Theo `phase_metrics.csv`, PDR sau thông báo ở 45 Mbps lần lượt là 71,42% và 86,01%. Cần đọc RT cùng mốc riêng của từng lượt và hiệu năng thực tế. Chưa kiểm tra lại chuỗi thời gian từng lượt.

**Đối chiếu dữ liệu chính.** Ở S3-H0, 2.400 ánh xạ luồng (20 seed × 120 luồng) trùng nhau giữa ECMP và WCMP, kể cả số byte. Với S1 ở 45 Mbps, S2 có 3 đường và S3-H2, cả 41 dòng trong `runs.csv` khớp nhau sau khi bỏ tên kịch bản và mã cấu hình. S3-H2 có JFI trung bình lần lượt 0,8123 và 0,9762, PDR 87,69% và 99,70% theo thứ tự ECMP và WCMP. Ở 164 lượt S4, nhật ký ghi lỗi lúc 50 s và cập nhật lúc 50,1 s. Cả 19.680 ánh xạ luồng trong pha chờ giữ nguyên đường trước lỗi. Sau cập nhật, mọi luồng chỉ dùng P2 hoặc P3. Đã đối chiếu tệp có sẵn, không biên dịch, chạy mô phỏng, chạy chương trình phân tích hay vẽ lại hình.

**Lưu trữ kết quả.** Bộ dùng để viết báo cáo gồm [7 bảng CSV](analysis/main/) và [45 biểu đồ PNG](figures/main/flows-120/). Git bỏ qua dữ liệu gốc `results/`, bản biên dịch và cấu hình máy. Giữ bản gốc để đối chiếu từng luồng, từng khoảng thời gian của mỗi lượt và XML khi cần.

**Phân tích cho phần IV.** Đã đọc các bảng trong `analysis/main/` để hướng dẫn phân tích theo mục 4.1–4.5 của đề cương. Không chạy lại chương trình. Các cặp số dưới đây theo thứ tự ECMP rồi WCMP.

- S1 có mất gói lần đầu trong các mức đã đo ở 10 Mbps với Dijkstra (1/1), 25 Mbps với ECMP (3/20, seed 7, 15, 20) và 40 Mbps với WCMP (1/20, seed 15). Ở 70 Mbps, thông lượng IP trung bình đạt 53,63 và 59,57 Mbps nhưng độ trễ lần lượt là 45,40 và 53,52 ms.
- S2 có JFI trung bình của WCMP cao hơn ở cả bốn cấu hình. Với 2 đường 15/45 Mbps, nhánh nhỏ chiếm 25% dung lượng và nhận 50,17% hoặc 25,58% tải. PDR tương ứng là 82,24% và 99,74%. Không tách riêng được tác động của số đường.
- S3-H2 có PTD trung bình trên P1 là 33,92% và 16,96% so với tỷ trọng dung lượng 16,67%. Thông lượng IP trung bình và nửa độ rộng khoảng tin cậy 95% là 40,54 ± 1,06 và 46,09 ± 0,20 Mbps. H2-delay làm độ trễ tăng từ 37,22 lên 54,16 ms và từ 19,25 lên 39,23 ms, thông lượng và jitter giữ nguyên.
- S4 ở 30 Mbps có PDR trước lỗi, trong pha chờ và sau thông báo lần lượt là 95,13%, 63,93%, 82,24% với ECMP và 99,995% (làm tròn), 79,33%, 99,74% với WCMP. Ở 45 Mbps, thông lượng trung bình trong riêng khoảng [51,0 s, 51,1 s) là 32,99 và 39,74 Mbps. Đọc cùng số lượt phục hồi ở trên. Chưa tính lại RT từ dữ liệu gốc của mỗi lượt.

Khi viết phần IV, chọn hình và số liệu trả lời RQ1–RQ3, ghi điều kiện đo, giải thích cơ chế và giới hạn. Chưa tạo bản thảo báo cáo.

**GitHub.** Đã tạo kho riêng tư [Phuc12012005/ns3-multipath-routing](https://github.com/Phuc12012005/ns3-multipath-routing), nối `origin` với kho cục bộ trên nhánh `main`. Khi tạo kho, Git bỏ qua cả `analysis/` và `figures/`. Quy tắc hiện tại trên máy được ghi ở mục lưu trữ kết quả phía trên. Đã đối chiếu các import cùng thông tin phiên bản đã cài và ghi ba thư viện trực tiếp vào [requirements.txt](requirements.txt). Chưa thử cài mới.

Đã bổ sung hướng dẫn clone, cài thư viện Python, chọn `NS3_BUILD` và lưu mã commit cùng dữ liệu vào [README.md](README.md). Đã đối chiếu bằng cách đọc Makefile và cấu trúc thư mục. Chưa chạy build, mô phỏng hoặc phân tích trong bước chuẩn bị GitHub.

Đã đẩy 17 tệp lên `origin/main` trong commit đầu tiên [9d13ef5](https://github.com/Phuc12012005/ns3-multipath-routing/commit/9d13ef52f16307272be7eddf055362bd8e1a37ba). Đã xác nhận GitHub báo kho riêng tư, mã commit trên máy và GitHub trùng nhau, `git diff --cached --check` không báo lỗi. S1 đã bắt đầu trước khi tạo Git nên chưa thể gắn dữ liệu đó với commit này. Chưa chọn giấy phép phân phối mã.

### Đề cương báo cáo đồ án môn học

**Phạm vi của đề cương.** Dùng tên và câu hỏi nghiên cứu ở mục 1 cho báo cáo và bài thuyết trình. Đánh giá ECMP và WCMP theo luồng với đối chứng đơn đường, giữ nguyên thiết kế S1–S4.

**Rà soát phương pháp theo tên đề tài.** Đã đối chiếu thiết kế với mã chọn đường, kịch bản, phép đo và tổng hợp Python. Thiết kế phù hợp để so sánh ECMP với WCMP theo dung lượng tĩnh trên các nhánh độc lập, với 120 luồng UDP cùng tốc độ. S3 cho biết hiệu năng của ba cấu hình định tuyến khi dung lượng các đường thay đổi. Phân bố byte và mức bận liên kết giúp giải thích chênh lệch hiệu năng. S1 ở 45 Mbps, S2 với 3 đường và S3-H2 trùng điều kiện, có thể dùng để kiểm tra chéo theo seed, không gộp thành ba mẫu độc lập.

**Đối chiếu ba mục tiêu với phép đo.** Đã đọc lại thiết kế, mã C++ và cách tổng hợp Python. S1 so sánh hiệu năng theo tải (RQ1). S2 và S3 đánh giá ảnh hưởng của cấu hình đường và mức chênh lệch dung lượng (RQ2). S4 đo khả năng phục hồi thông lượng sau khi ngắt liên kết trên P1 với độ trễ thông báo cố định 100 ms (RQ3). PTD theo pha không cho biết từng luồng đổi từ đường nào sang đường nào. Nếu cần nêu điều đó, đối chiếu `mapping.csv` theo cùng luồng và lượt. Không suy ra tốc độ hội tụ giao thức. Ở S4 tải 45 Mbps, PTD trung bình sau thông báo trên P2/P3 là 50,17%/49,83% với ECMP và 25,58%/74,42% với WCMP. Đây là số đọc từ `distribution.csv`, cần diễn giải cùng PDR và mốc RT ở trên.

**Cấu trúc báo cáo.** [Đề cương](REPORT_OUTLINE.md) gồm năm phần chính. Mục II phân biệt tìm đường và chọn tuyến cho luồng. Mục III nêu các phép đo. Mục IV so sánh hiệu năng theo S1–S4, sau đó tổng hợp theo RQ1–RQ3. Không bổ sung thí nghiệm thay đổi số luồng hay phần phân tích thống kê riêng.

Đã xóa tệp bản thảo báo cáo theo yêu cầu và gỡ các liên kết đến tệp này trong đề cương và tài liệu dự án. Ba hình minh họa trong đề cương là nội dung dự kiến.

**Tài liệu bàn giao.** Đã đồng bộ [README](README.md), [hướng dẫn viết](REPORT_PROMPT.md) và [đề cương](REPORT_OUTLINE.md) với mục 1, 6–8. Báo cáo tiếng Anh gồm Abstract, năm phần chính và References. Phần V chỉ có Conclusion. Đã thống nhất các tiêu đề, hướng dẫn ghi chú thích và chỉ rõ nguồn xác nhận ánh xạ H0, S4. Giữ gợi ý số trang. Viết ngắn gọn, không trình bày mã nguồn. Đã đối chiếu câu hỏi nghiên cứu, phạm vi S1–S4 và tên cột trong các bảng có sẵn. Không còn liên kết đến tệp đã xóa. Chỉ sửa Markdown, không chạy mô phỏng, phân tích dữ liệu hoặc tạo hình.

**Đánh giá trước khi chỉnh sửa hướng dẫn viết báo cáo.** Đã đối chiếu prompt với đề cương, mã đo lường và bảng S2, S4. Các điểm cần làm rõ gồm cách xác định mức tải đầu tiên có mất gói, diễn giải khoảng tin cậy, phục hồi theo mốc riêng và xử lý dữ liệu thiếu. Các điều chỉnh được ghi dưới đây.

**Chấm tài liệu Markdown trước khi chỉnh sửa.** Đã đọc lại 5 tệp và đánh giá theo mục đích, độ rõ ràng, nhất quán và khả năng sử dụng. Điểm tham khảo trên thang 10 gồm AGENTS 9,5, README 9, REPORT_OUTLINE 8,5, PROJECT_CONTEXT 8 và REPORT_PROMPT 7,5. Trung bình 8,5. Ưu tiên làm rõ cách diễn giải RT và độ bất định trong prompt, sau đó bổ sung cách tổng hợp số liệu trong đề cương. Chỉ cập nhật tiến độ trong tệp này, chưa chỉnh bốn tệp còn lại hoặc chạy chương trình.

**Cập nhật đề cương.** Đã giữ câu hỏi chính, bổ sung RQ1–RQ3 và liên kết từng câu với kịch bản và chỉ số. Bổ sung cách dùng nghiên cứu liên quan, ghép cặp seed, tổng hợp theo lượt, diễn giải S1 và S4, thảo luận giới hạn ở mục 4.5 và trích dẫn IEEE. Đã đối chiếu 14 + 4 + 6 + 4 cấu hình với mục 7 và giữ năm phần chính. Chưa thay đổi thiết kế hoặc chạy chương trình.

**Cập nhật hướng dẫn viết báo cáo.** Đã đồng bộ prompt với RQ1–RQ3, thêm hướng dẫn chọn bảng, kiểm tra độ phủ, đọc khoảng tin cậy và diễn giải kết quả theo từng kịch bản. Đã nêu cách xử lý dữ liệu thiếu, kiểm chứng trích dẫn IEEE và tự rà soát bản thảo. Đã đọc tiêu đề các CSV S4 để đối chiếu tên cột. Chưa chạy chương trình, chưa thử tạo báo cáo. Đã đọc lại hai tệp và đối chiếu với mục 1, 6, 7 và 9. Câu hỏi chính, 28 cấu hình, 1.148 lượt dự kiến, tám chỉ số và cách tổng hợp giữ nguyên. Đã làm rõ công thức thông lượng toàn lượt và bốn trạng thái RT. Chưa đánh giá chất lượng bản báo cáo do AI tạo.

**Bàn giao trên GitHub.** Đã đẩy [commit 836ca1f](https://github.com/Phuc12012005/ns3-multipath-routing/commit/836ca1f5361657c2a0f9b39f831d3c343f213e0a) lên `origin/main` của kho riêng tư. Đã đối chiếu mã commit và danh sách tệp qua GitHub. Tổng cộng 71 tệp gồm 7 CSV, 45 PNG, 5 Markdown và 14 tệp mã nguồn, cấu hình và phụ thuộc. `git diff --cached --check` không báo lỗi. Giữ nguyên mã mô phỏng, phân tích, vẽ biểu đồ và thiết kế thực nghiệm. README đã liên kết các bảng và hình, bổ sung bảng H2 đối chiếu với `distribution.csv`, tách thao tác sau khi clone khỏi thao tác cần dữ liệu gốc và dùng thư mục mới để tránh trùng đầu ra. Các lệnh được đối chiếu bằng cách đọc mã, chưa chạy lại.

**Đánh giá khả năng tạo báo cáo từ hướng dẫn hiện tại.** Đã đọc lại prompt, đề cương và README, đối chiếu với bảng kết quả và cách lấy dữ liệu cho biểu đồ. Hướng dẫn đủ để viết bản thảo có cơ sở. Khi rà bản thảo, kiểm tra giải thích trường hợp JFI của ECMP tăng nhưng PDR giảm từ H3 sang H4, phân biệt hình PDR và MLU toàn lượt của S4 với số đo theo pha, và tránh lặp nội dung giữa mục 4.5, Kết luận và Tóm tắt. Chưa có bản báo cáo để đánh giá trực tiếp lập luận, nguồn trích dẫn và bố cục trang. Chỉ ghi nhận đánh giá tại đây, không sửa prompt hay chạy chương trình.

**Đồng bộ ghi chú phân tích.** Đã đẩy [commit db2389a](https://github.com/Phuc12012005/ns3-multipath-routing/commit/db2389a82bc401d40c8ff5de4aacdcf9ce1126b0) lên `origin/main`. Đã xác nhận mã commit tại máy và trên GitHub trùng nhau, kiểm tra khoảng trắng không báo lỗi. Thay đổi chỉ gồm ghi chú phân tích S1–S4 và đánh giá hướng dẫn viết trong tài liệu này. Giữ nguyên prompt, đề cương và quy tắc bỏ qua dữ liệu thô.

**Phân công học và thuyết trình.** Đã cập nhật [hướng dẫn cho 4 thành viên](PHAN_CONG_THUYET_TRINH.md) theo mục 1 và đề cương mới. Mỗi người tự chuẩn bị, nói một lượt và phụ trách phản biện phần của mình. TV1 đặt bài toán, vẽ mạng 8 nút và nêu RQ1–RQ3 (vừa sức, slide 1–2). TV2 giải thích bước Dijkstra dùng chung, cách chọn tuyến và ví dụ tính tay (khó nhì, slide 3–5). TV3 phụ trách thiết kế S1–S4, tám phép đo và trục thời gian phục hồi (vừa sức, slide 6–8). TV4 so sánh hiệu năng ba cấu hình, giải thích bằng phân tải và kết luận theo RQ1–RQ3 (khó nhất, slide 9–13). Đã đối chiếu phạm vi với mục 3–7, số đo S1–S4 với bảng có sẵn, gồm khoảng tin cậy H2, thông lượng ở khoảng 51,0–51,1 s, PDR theo pha và RT có điều kiện ở S4 tải 45 Mbps. Chỉ sửa Markdown, không chạy lại chương trình hoặc tính lại RT từ dữ liệu gốc. Phương án 13 slide trong 15 phút là gợi ý. Chưa chốt tên người nói hoặc tạo slide.

**Điều chỉnh trọng tâm bài nói.** Đã cập nhật [phân công](PHAN_CONG_THUYET_TRINH.md) theo định hướng ở mục 1, giữ bốn phần độc lập và mức độ khó. Đã đọc `routing.h` để xác nhận cả ba cấu hình cùng dùng Dijkstra tìm tập đường ngắn nhất, sau đó chọn tuyến khác nhau. Đã đối chiếu bốn chỉ số đầu cuối S3-H2 trên slide 11 với `analysis/main/compare.csv`. Chỉ sửa tài liệu, không chạy lại chương trình.

**Đổi tên đề tài.** Đã đưa tên chính thức vào cả sáu tệp Markdown, sửa câu hỏi ở mục 1, làm rõ vai trò của Dijkstra và ưu tiên hiệu năng đầu cuối ở mục 3, 6–8. Đã đối chiếu với quy tắc chọn đường và các chỉ số S3-H2 trong bảng có sẵn. Đã đồng bộ đề cương và hướng dẫn viết báo cáo. Mục 3.4.1 trình bày hiệu năng đầu cuối, mục 3.4.2 giải thích phân bố lưu lượng và sử dụng liên kết, mục 3.4.3 đo phục hồi. Đã sửa tham chiếu công thức thông lượng và ghép RQ1 với S1, RQ2 với S2–S3, RQ3 với S4. Đã bổ sung bảng H2 vào README, đối chiếu trung bình và nửa độ rộng khoảng tin cậy 95% với `metrics.csv`. Đã rà cả sáu tệp, xác nhận tên chính thức thống nhất, không còn tên cũ và các tham chiếu RQ khớp từng kịch bản. Thay đổi chỉ gồm sáu tệp Markdown. Không sửa mã hoặc chạy lại mô phỏng, phân tích hay vẽ hình.

**Đồng bộ tài liệu lên GitHub.** Đã đẩy [commit edae597](https://github.com/Phuc12012005/ns3-multipath-routing/commit/edae597cd4c42c84df6a4e59b80a9f1612961ebb) lên `origin/main` của kho riêng tư. Commit gồm năm tệp Markdown đã sửa và tệp phân công thuyết trình mới. Đã xác nhận mã commit trên máy trùng với nhánh `main` trên GitHub sau khi đẩy. Kiểm tra khoảng trắng không báo lỗi. Mã nguồn và dữ liệu giữ nguyên.

**Yêu cầu bản tiếng Anh.** Đã cập nhật ngôn ngữ bản nộp trong đề cương, hướng dẫn viết và README. Đã đọc lại bảng độ phủ, đủ 28 cấu hình với 1/20/20 lượt.

**Trạng thái báo cáo Word.** Đã sửa và lưu tiêu đề trên bìa `ET4080E_ECMP_WCMP_Report.docx`. Còn chờ đối chiếu Abstract, mục tiêu, phần IV và Conclusion với đề cương hiện hành. Ở lần rà gần nhất, mục lục vẫn dùng cách đánh số câu hỏi cũ. Khi rà phần thân bài và cập nhật mục lục, dùng RQ1 cho S1, RQ2 cho S2–S3 và RQ3 cho S4.

**Đối chiếu phân công với báo cáo tiếng Anh.** Đã thêm tên tiếng Anh và bảng tra mục đọc cho từng thành viên vào [phân công](PHAN_CONG_THUYET_TRINH.md). Đã rà thứ tự 13 slide, tổng thời lượng gợi ý 15 phút và tên chương theo đề cương. Giữ hướng dẫn nhóm bằng tiếng Việt.

**Tin nhắn phân công.** Đã soạn bản ngắn để người dùng tự gửi vào nhóm, khớp bốn phần và thời lượng gợi ý trong tài liệu phân công. Đã đối chiếu liên kết kho riêng tư với `origin` trên máy. Chưa gửi tin nhắn hay kiểm tra quyền truy cập của từng thành viên.

**Rà soát tài liệu.** Đã so sánh năm tệp Markdown với `c3c1715` trên `origin/main`. Các số liệu chính bổ sung cho slide 9–12 khớp các bảng CSV có sẵn. Đã sửa ghi chú slide 7 để làm rõ cách dùng ba cấu hình trùng điều kiện trong từng kịch bản và tránh tính chúng thành ba mẫu độc lập. Đã rút gọn ghi chú báo cáo, phân biệt tiêu đề đã lưu với nội dung còn chờ đối chiếu. Lần này chỉ chỉnh Markdown, chưa kiểm tra lại bản Word.

**Đồng bộ hướng dẫn báo cáo tiếng Anh và thuyết trình.** Đã đẩy năm tệp Markdown trong [commit 4439f78](https://github.com/Phuc12012005/ns3-multipath-routing/commit/4439f78d167cb562871f3fbdc7d26d3cd2e4a03c) lên `origin/main`. Đã xác nhận mã commit trên GitHub trùng với bản cục bộ sau khi đẩy. Kiểm tra khoảng trắng không báo lỗi. Giữ nguyên mã nguồn và dữ liệu.

**Bước tiếp theo.** Nhóm phân người theo thế mạnh, điều chỉnh thời lượng và tập trả lời câu phản biện trong từng phần. Chuẩn bị thêm ba hình minh họa lý thuyết ở mục 8, kiểm chứng nguồn trích dẫn và đối chiếu số liệu trong bản thảo. Giữ bản sao dữ liệu gốc trên máy để tra cứu từng luồng hoặc kiểm tra lại RT từ từng khoảng 100 ms khi cần.

### Chạy thực nghiệm chính

```bash
cd "$HOME/Documents/data comm"
source ~/ns3-env/bin/activate
make
./simulation --scenario=S1
cat results/main/S1/comparison/coverage.csv
head -n 12 results/main/S1/comparison/compare.csv
```

S1 dự kiến có 14/14 cấu hình đủ bộ. Chạy riêng từng lệnh `./simulation --scenario=S2`, `./simulation --scenario=S3`, `./simulation --scenario=S4` cho các kịch bản còn lại. Khi chạy lại với mã mới, dùng thư mục mới. Kế hoạch khi tiếp tục chỉ đối chiếu tham số, không nhận diện thay đổi mã.

### Kiểm thử Dijkstra đơn đường khi cần chẩn đoán

Chạy trực tiếp từng lệnh, không tạo script chạy hộ. Đã bỏ `run.sh` và ghi quy tắc chạy từng lệnh vào AGENTS.md. Dùng đường dẫn tương đối không có khoảng trắng cho `--output`. Hiện còn kết quả 5 Mbps trong `results/check`. Bảng bên dưới ghi số liệu lịch sử. Tải là tổng payload Mbps, 120 luồng UDP lệch pha đều, 97 s phát và 2 s chờ gói cuối. Throughput tính toàn bộ byte IP nhận được kể cả giai đoạn chờ, chia cho 97 s. Bản mới chọn đường tại S và cài tuyến tĩnh ở nút trung gian. Trace PhyTxBegin ghi cả hai chiều.

Chạy từng dòng dưới đây. Sau khi sửa mã C++, chạy lại `make`. Chọn tên thư mục đầu ra mới mỗi lần.

```bash
cd "$HOME/Documents/data comm"
source ~/ns3-env/bin/activate
make
./simulation --scenario=check --algorithm=Dijkstra --load=5 --output=results/test5
cat results/test5/summary.csv
cat results/test5/paths.csv
```

| Mã lần chạy cũ | Mbps tải | Gửi / nhận / mất | Mbps IP | Delay ms | PDR % | Jitter ms |
|---|---:|---|---:|---:|---:|---:|
| run-8ya3aQzX | 5 | 59205 / 59205 / 0 | 5.136797 | 17.5296 | 100 | 0 |
| run-DBRDP4iz | 15 | 177613 / 115138 / 62475 | 9.989705 | 101.4726 | 64.8252 | 0.335896 |

Cả hai lần chỉ P1 truyền, từng hop bằng số gói nhận. Python tính lại từ XML khớp CSV với sai số tương đối dưới 1e-5, đủ 120 flow và hai lần chuyển tiếp mỗi gói nhận. Các số này chỉ là mốc Dijkstra cũ, không dùng để kết luận về đa đường.


## 12. Tài liệu tham khảo

- [WCMP: Weighted Cost Multipathing for Improved Fairness in Data Centers (EuroSys 2014)](https://research.google/pubs/wcmp-weighted-cost-multipathing-for-improved-fairness-in-data-centers/)

- ns-3: https://www.nsnam.org/
- Installation guide: https://www.nsnam.org/docs/installation/html/
- Tutorial 3.45: https://www.nsnam.org/docs/release/3.45/tutorial/html/
- FlowMonitor: https://www.nsnam.org/docs/models/html/flow-monitor.html
- Source repository: https://gitlab.com/nsnam/ns-3-dev

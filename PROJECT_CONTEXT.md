# PROJECT_CONTEXT — Đánh giá định tuyến đa đường theo trọng số (WCMP) trong mạng IP có dây bằng mô phỏng ns-3

## 1. Mục tiêu và trạng thái

Theo [AGENTS.md](AGENTS.md), trợ lý cập nhật tài liệu này ngay sau mỗi việc hoàn thành. Với công việc lập trình, trợ lý viết mã và hướng dẫn bằng tiếng Việt, người dùng tự biên dịch, chạy thử và gửi đầu ra để trợ lý kiểm tra. Đã cập nhật quy trình này trong AGENTS.md theo yêu cầu người dùng.

**Tên đề tài đã chốt**: Đánh giá định tuyến đa đường theo trọng số (WCMP) trong mạng IP có dây bằng mô phỏng ns-3

### Mục tiêu

Xây dựng môi trường mô phỏng trên Linux để triển khai, so sánh và đánh giá thuật toán định tuyến đa đường (Multipath Routing). Ba mục tiêu chính: hiệu năng truyền tải, cân bằng tải và khả năng phục hồi sau sự cố.

- Ngôn ngữ mô phỏng: C++; phân tích dữ liệu: Python.
- Mô hình đã duyệt là mạng IP có dây với liên kết point-to-point.
- Đã cài và chạy thử ns-3.45 trên Ubuntu 22.04.5 LTS. Đã kiểm tra môi trường Python và vẽ thử biểu đồ (mục 2).
- Khi rà soát mã, đã chạy `./ns3 build multipath-routing` thành công (không cần biên dịch lại) và chạy Dijkstra 5 Mbps trong thư mục tạm. Cả CSV và XML trùng từng byte với `results/check`. Mỗi hop P1 truyền 59.205 gói, P2 và P3 đều 0. Throughput IP 5,136797 Mbps, Delay 17,5296 ms, PDR 100%, Jitter 0 ms. Chưa chạy lại 15 Mbps trong lần rà soát này.
- Ưu tiên công cụ tối thiểu, không cài thành phần không cần thiết.

### Trạng thái phê duyệt

- Đã chốt hướng A. Nhóm so sánh các thuật toán chọn đường và phân phối tải có sẵn theo hiệu năng truyền tải, cân bằng tải và khả năng phục hồi lưu lượng sau lỗi. Mô phỏng OSPF/BGP và đo thời gian hội tụ giao thức nằm ngoài phạm vi hiện tại. Đề tài không yêu cầu sáng tạo hay cải tiến thuật toán.
- Đã duyệt kế hoạch, gồm công cụ, cấu hình ban đầu, ECMP theo luồng, 8 tiêu chí, 4 kịch bản và lộ trình.
- Đã duyệt quy ước xác định thời điểm phục hồi ở mục 6.
- Đã chốt WCMP theo luồng làm Proposed Algorithm, đối chiếu với Dijkstra đơn đường và ECMP theo luồng. Áp dụng 4 kịch bản cập nhật ở mục 7, 120 flow, cost 1/link và thông báo lỗi sau 100 ms ở S4.
- Người dùng đã chốt chạy mỗi kịch bản bằng một lệnh C++ để tự so sánh cả ba thuật toán. Đã viết phần điều phối S1–S4. Khi rà soát để đưa lên GitHub, thấy tiến trình `./simulation --scenario=S1` đang chạy và đã có dữ liệu từng lượt. Chưa xác nhận phiên bản tệp thực thi hoặc kết quả tổng hợp. Các kết quả FlowMonitor ở 5 và 15 Mbps thuộc bản cũ (mục 11). Đã kiểm tra ns-3.45, Python 3.10.12, NumPy 2.2.5, Pandas 2.2.3 và Matplotlib 3.10.9 trước khi sửa mã.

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

## 3. Thuật toán đối chứng và thuật toán đề xuất

| Thuật toán | Vai trò |
|---|---|
| Dijkstra single-path | Chọn một đường ngắn nhất; đối chứng đơn đường |
| ECMP | Phân phối các flow qua các đường có chi phí bằng nhau |
| WCMP theo luồng (Proposed Algorithm) | Phân phối luồng theo trọng số dung lượng đường đi. Ở S3-H2, tỷ lệ mục tiêu là 1:2:3. |

### Quy tắc chọn đường đã chốt

Dùng WCMP (Weighted Cost Multipath) có sẵn trong tài liệu nghiên cứu. Cách gán trọng số dưới đây dành cho topology các nhánh độc lập của nhóm.

- Gán cost 1 cho mỗi link đang hoạt động. Dijkstra chọn đường ít hop nhất, phá hòa theo ID đường nhỏ nhất. ECMP và WCMP dùng toàn bộ đường ngắn nhất còn hoạt động, sắp theo ID.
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

Có thể chạy bổ sung 12 flow để kiểm tra độ nhạy với số flow. Dùng nhiều luồng để ECMP theo luồng có thể khai thác nhiều đường. Tổng tải được chia đều cho 120 flow, trừ khi kịch bản quy định khác. Cần cố định địa chỉ đích logic và cách tạo flow giữa các thuật toán. Băng thông danh định là tốc độ link, không phải goodput ứng dụng; header làm giảm tải payload tối đa. Thời gian cuối dành cho gói đang truyền; kiểm tra hàng đợi đã thoát hết hoặc ghi nhận gói chưa hoàn tất.

## 6. Bộ 8 tiêu chí đánh giá chính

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
- JFI = (sum(x_i))² / (n × sum(x_i²)); x_i là tải trên path i khi các đường có cùng dung lượng, hoặc tải/dung lượng bottleneck của path khi dung lượng khác nhau. Tính trên tất cả đường khả dụng, kể cả đường không dùng. Không xác định nếu tất cả tải bằng 0.
- PTD_i = 100 × B_i / sum(B_j); B_i là byte dữ liệu được phân vào path i, đếm một lần tại điểm chọn đường. Không cộng byte trên mọi hop vì sẽ đếm trùng.
- U_l = 100 × R_l / C_l; MLU = max(U_l). R_l là tốc độ byte truyền quy đổi sang bit/s trên link l, C_l là dung lượng bit/s. Định nghĩa lớp đo và chiều truyền nhất quán. So sánh MLU cùng mức tải phục vụ.
- RT = 1000 × (t_restored − t_failure), tính bằng ms khi hai mốc thời gian tính bằng giây.

### Quy tắc xác định thời điểm phục hồi (đã duyệt)

1. Với từng thuật toán trong từng lần chạy, lấy thông lượng IP nhận được trung bình trong 10 giây ngay trước lỗi làm mốc. Khi lỗi xảy ra ở giây 50, khoảng tham chiếu là [40 s, 50 s).
2. Từ lúc xảy ra lỗi, đo thông lượng theo các khoảng 100 ms liên tiếp, không chồng lấn. Mỗi khoảng phải đạt ít nhất 90% mốc tham chiếu để được tính là đạt. Nếu một khoảng dưới ngưỡng, đếm lại từ đầu.
3. Xác nhận phục hồi khi có 3 khoảng đạt liên tiếp (300 ms). Lấy t_restored là thời điểm bắt đầu khoảng đầu tiên của chuỗi đạt này.
4. Nếu hết mô phỏng mà chưa phục hồi, ghi RT là N/A và trạng thái timeout. Ghi nhận riêng trường hợp không có gián đoạn. Nếu mốc tham chiếu bằng 0, ghi RT là N/A.


Mẫu số bằng 0: ghi N/A thay vì tự gán kết quả. Throughput cao, PDR cao, delay/jitter thấp là mong muốn; JFI gần 1 phù hợp mục tiêu cân bằng; PTD phù hợp dung lượng và chính sách; MLU thấp với cùng tải phục vụ; RT thấp.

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

Mỗi cấu hình chạy cả Dijkstra, ECMP và WCMP. Các dãy dung lượng dưới đây tính bằng Mbps theo thứ tự P1, P2, … và áp dụng cho cả 3 link trên từng nhánh. Mặc định mỗi link có delay 5 ms và cost 1, kể cả khi dung lượng khác nhau. Tải là tổng tốc độ payload UDP. Các giá trị kỳ vọng dưới đây giả định chia tải đúng tỷ lệ, bỏ qua overhead và sai lệch hash. Đã chạy thử một số cấu hình theo mục 11, chưa đo đủ toàn bộ ma trận.

### S1 — Traffic Load Variation

- Đánh giá khả năng chịu tải với 3 path 10/20/30 Mbps. Tăng tải từ 5 đến 70 Mbps, bước 5 Mbps (14 mức).
- Theo dõi Throughput, Delay, PDR, Jitter và MLU. Với phân phối lý tưởng, P1 đạt dung lượng danh định khi tổng tải ECMP đạt 30 Mbps. Với WCMP, cả ba nhánh cùng đạt giới hạn ở 60 Mbps.

### S2 — Number of Paths Variation

Giữ tải 45 Mbps, tổng dung lượng 60 Mbps và tỷ lệ lớn nhất/nhỏ nhất bằng 3. Với k nhánh độc lập, dùng 2 + 2k node.

| Số path | Số node | Dung lượng từng nhánh (Mbps) |
|---:|---:|---|
| 2 | 6 | 15/45 |
| 3 | 8 | 10/20/30 |
| 4 | 10 | 7,5/12,5/17,5/22,5 |
| 5 | 12 | 6/9/12/15/18 |

So sánh Throughput, JFI, PTD, MLU và PDR. Phân bố dung lượng thay đổi cùng số path nên cần nêu giới hạn này khi diễn giải ảnh hưởng của số đường.

### S3 — Bandwidth Heterogeneity Variation

Giữ 3 path, tổng dung lượng 60 Mbps và tải 45 Mbps. Tăng dần mức chênh lệch dung lượng để đánh giá JFI, PTD, MLU, Throughput và PDR.

| Cấu hình | P1 | P2 | P3 | Max/Min |
|---|---:|---:|---:|---:|
| H0 | 20 | 20 | 20 | 1 |
| H1 | 15 | 20 | 25 | 1,67 |
| H2 | 10 | 20 | 30 | 3 |
| H3 | 5 | 20 | 35 | 7 |
| H4 | 5 | 10 | 45 | 9 |

- H0 là đối chứng để kiểm tra ánh xạ ECMP và WCMP trùng nhau. Ở H2, tải kỳ vọng tại S là 15/15/15 Mbps với ECMP và 7,5/15/22,5 Mbps với WCMP. Đo PTD trước khi mất gói và tính JFI trên tải phân vào từng nhánh chia cho dung lượng.
- Thử nghiệm bổ sung H2-delay dùng delay 5/10/15 ms mỗi link lần lượt trên P1/P2/P3. So với H2 để đánh giá Throughput, Delay và Jitter. Tách kết quả khỏi chuỗi H0–H4.

### S4 — Link Failure

Dùng 3 path 10/10/30 Mbps, chạy 100 s. Vô hiệu hóa hai chiều link R1–R2 của P1 tại t = 50 s và giữ lỗi đến cuối run. Mô phỏng thông báo lỗi tới S sau 100 ms (t = 50,1 s) cho cả ba thuật toán. Không cập nhật tuyến sớm. Kiểm tra link lỗi ngừng truyền và S ngừng gán flow cho P1 sau thông báo.

| Tải (Mbps) | Mục đích |
|---:|---|
| 8 | Kiểm tra phục hồi khi ngay cả đường đơn cũng đủ dung lượng |
| 15 | Kiểm tra phục hồi đa đường ở tải thấp |
| 30 | Đánh giá phân phối lại tải khi hai đường còn lại đủ tổng dung lượng |
| 45 | Đánh giá quá tải khi tổng dung lượng còn lại chỉ đạt 40 Mbps |

- Ở tải 30 Mbps, ECMP dự kiến chuyển từ 10/10/10 sang 0/15/15 Mbps, WCMP từ 6/6/18 sang 0/7,5/22,5 Mbps. ECMP có thể timeout nếu thông lượng sau lỗi không đạt 90% mốc trước lỗi.
- Đo RT từ thời điểm lỗi theo mục 6, Throughput theo thời gian, PDR, MLU và PTD trước/sau lỗi. Báo cáo riêng timeout và trường hợp không gián đoạn. Đối chiếu RT với thông lượng tuyệt đối vì mỗi thuật toán dùng mốc riêng. Độ trễ thông báo cố định không phản ánh tốc độ phát hiện lỗi của giao thức.

## 8. Biểu đồ cần xuất

| Kịch bản | Trục X | Trục Y | Dạng |
|---|---|---|---|
| S1 | Tổng tải | Throughput, Delay, PDR, Jitter, MLU | Đường |
| S2 | Số path | Throughput, JFI, MLU, PDR | Đường |
| S3 | H0–H4 | Throughput, JFI, MLU, PDR | Đường |
| S2, S3 | Path ID | PTD theo cấu hình | Cột nhóm |
| S4 | Thời gian mô phỏng | Throughput theo mức tải, đánh dấu lỗi và thông báo | Đường |
| S4 | Tổng tải | RT, PDR, MLU | Cột nhóm |
| S4 | Path ID | PTD trước và sau lỗi theo mức tải | Cột nhóm |

Vẽ riêng từng metric, so sánh ba thuật toán cùng điều kiện. Thêm khoảng tin cậy 95% cho các run độc lập, không tạo khoảng tin cậy giả cho kết quả tất định. Ghi số run timeout và không gián đoạn bên cạnh RT, không thay timeout bằng 0.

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

1. **Đã hoàn thành.** Kiểm tra bản phân phối Linux, phiên bản ns-3, Python và các thư viện cần thiết.
2. **Đã hoàn thành.** Tạo topology 8 node, 3 path trong scratch; chạy UDP trên một đường với Dijkstra.
3. **Đã hoàn thành.** Tích hợp FlowMonitor, kiểm tra 4 metric cơ bản và xuất CSV/XML.
4. **Đã hoàn thành.** ECMP theo luồng.
5. **Đã triển khai.** WCMP theo luồng, đã kiểm tra H0 và chạy thử H2.
6. **Đã triển khai.** Path/link tracing, event logging và 4 metric đặc trưng.
7. **Đã viết C++ chạy theo kịch bản, đã thấy S1 bắt đầu chạy.** Mỗi lệnh `./simulation --scenario=S1` (hoặc S2, S3, S4) lập `plan.csv`, chạy Dijkstra một lần và 20 cặp ECMP/WCMP cùng seed cho mỗi cấu hình. Tổng cộng 28 cấu hình kể cả H2-delay, 1.148 lượt. Sau từng lượt, gọi `Simulator::Destroy()` và chuyển thư mục tạm sang `results/main/<kịch bản>/runs/`. Dùng `--resume` với cùng bản mã và kế hoạch để tiếp tục. Vẫn có thể chỉ định `--algorithm` cho một lượt riêng. Đã đọc mã đối chiếu với ma trận ở mục 7.
8. **Đã nối bước tổng hợp Python, chưa chạy.** Sau lượt cuối, C++ gọi `python3 scripts/analyze_results.py` với `--scenario`. Python kiểm tra khóa từng lượt với `plan.csv`, độ phủ và số liệu rồi xuất `comparison/compare.csv` có ba cột thuật toán, cùng bảng chi tiết và khoảng tin cậy. Bỏ qua thư mục tạm khi phân tích chung. Đã rà soát cách truyền tham số và cột CSV bằng cách đọc mã. Còn chờ kiểm tra trên kết quả thật, vẽ PNG vẫn là bước riêng.

### Kết quả trong quá trình triển khai

Các số đo dưới đây lấy trước refactor. Đã cập nhật [README.md](README.md) theo quy trình một lệnh cho mỗi kịch bản, gồm cách biên dịch, tiếp tục khi bị ngắt, đọc bảng, kiểm tra riêng và vẽ biểu đồ. Số lượt dự kiến lần lượt là 574, 164, 246 và 164 cho S1–S4.

| Thứ tự | Trạng thái triển khai và kiểm tra |
|---|---|
| 4a | Đã cấu hình số nhánh, tốc độ, delay và tính khoảng cách Dijkstra từ D, cài tuyến cho từng nhánh. Build thành công sau khi đổi tên kiểu Config để tránh trùng ns3::Config. Chạy lại 5 Mbps khớp 59.205 gói nhận, 5,136797 Mbps, PDR 100%, Delay 17,5296 ms, Jitter 0 ms. |
| 4b | Đã cố định IP/port, chọn tuyến theo hash 5-tuple tại S, kiểm tra byte IP từng flow với FlowMonitor. ECMP 5 Mbps seed 1 chia 45/32/43 flow, nhận đủ 59.205 gói. |
| 5 | Đã triển khai WCMP theo dung lượng. S3-H0 seed 1 có cả mapping và XML trùng từng byte với ECMP, S3-H2 WCMP cho 25/31/64 flow. Chưa đo đủ 20 seed để kết luận về tỷ lệ. |
| 6 | Đã tích hợp PTD, JFI, MLU, RT, trace, log và CSV. Bản trước refactor chạy 5 Mbps có JFI 1/3, MLU 51,4649%. S4 Dijkstra 8 Mbps RT 200 ms. S4 seed 1 ở 30 Mbps ECMP 400 ms, WCMP 100 ms. Chưa thử timeout. Từ đây người dùng tự chạy, trợ lý hướng dẫn và đọc kết quả. |
| 7 | Đã viết cấu hình S1–S4, H2-delay, lỗi hai chiều 50 s và thông báo 50,1 s. Trước refactor đã chạy một số cấu hình S3 và S4, chưa chạy S1, S2 hay đủ ma trận. |
| 8 | Đã viết scripts/analyze_results.py và scripts/plot_results.py. Đối chiếu byte, MLU, JFI, PTD, RT, cặp seed, H0 và xuất bảng độ phủ, khoảng tin cậy Student 95%, biểu đồ S1–S4, H2-delay và vùng quanh sự cố. Chưa chạy Python theo quy trình mới. Cần kiểm tra với CSV bản mới. |


**Refactor.** Đã tách phần cấu hình, chọn đường, mạng, trace, RT, FlowMonitor và báo cáo thành 7 header, sau đó thêm header thứ 8 để lập kế hoạch chạy theo kịch bản. Các lần chạy trong bảng trên thuộc bản trước refactor.

**Bước hiện tại.** Đã rà soát tĩnh lời gọi ns-3.45, vòng đời mô phỏng và chế độ chạy đơn. Với S1–S4, các tùy chọn riêng của một lượt như `--run=1` đòi hỏi `--algorithm` để tránh khởi động cả kịch bản ngoài ý muốn. Khi rà soát thư mục, đã thấy `simulation`, `results/main/S1/plan.csv` và thư mục các lượt đã lưu. Chờ S1 kết thúc rồi đối chiếu phần cuối log, toàn bộ `coverage.csv` và 12 dòng đầu của `compare.csv`. Không mở thêm tiến trình ghi cùng thư mục.

**GitHub.** Đã tạo kho riêng tư [Phuc12012005/ns3-multipath-routing](https://github.com/Phuc12012005/ns3-multipath-routing), nối `origin` với kho cục bộ trên nhánh `main`. Đã dùng `git check-ignore` xác nhận `.gitignore` loại `simulation`, `results/`, `analysis/`, `figures/`, `.venv/` và `.env`. Đã đối chiếu các import cùng thông tin phiên bản đã cài và ghi ba thư viện trực tiếp vào [requirements.txt](requirements.txt). Chưa thử cài mới. Không can thiệp vào tiến trình S1.

Đã bổ sung hướng dẫn clone, cài thư viện Python, chọn `NS3_BUILD` và lưu mã commit cùng dữ liệu vào [README.md](README.md). Đã đối chiếu bằng cách đọc Makefile và cấu trúc thư mục. Chưa chạy build, mô phỏng hoặc phân tích trong bước chuẩn bị GitHub.

Đã đẩy 17 tệp lên `origin/main` trong commit đầu tiên [9d13ef5](https://github.com/Phuc12012005/ns3-multipath-routing/commit/9d13ef52f16307272be7eddf055362bd8e1a37ba). Đã xác nhận GitHub báo kho riêng tư, mã commit trên máy và GitHub trùng nhau, `git diff --cached --check` không báo lỗi. S1 đã bắt đầu trước khi tạo Git nên chưa thể gắn dữ liệu đó với commit này. Chưa chọn giấy phép phân phối mã.

### Gợi ý bố cục bài báo

Đã đối chiếu bố cục IMRaD với kế hoạch ở mục 3–7. Có thể tách phần nghiên cứu liên quan và cấu hình mô phỏng, trình bày kết quả theo S1–S4 rồi thảo luận giới hạn. Đây là gợi ý, chưa chốt mẫu bài. Có thể viết phương pháp trước. Chờ số liệu bản mới để hoàn thiện kết quả, kết luận và tóm tắt. Không thay đổi mã hay chạy mô phỏng trong bước này.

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

# Đánh giá hiệu năng định tuyến đa đường với ECMP và WCMP trong mạng IP có dây bằng mô phỏng ns-3

> Trong mạng IP có dây, việc chọn định tuyến đơn đường, ECMP hay WCMP ảnh hưởng thế nào đến hiệu năng đầu cuối khi tải hoặc cấu hình đường đi thay đổi và đến khả năng phục hồi thông lượng sau sự cố liên kết?

Dự án đánh giá hiệu năng định tuyến đa đường (*multipath routing*) qua thông lượng IP, độ trễ, tỷ lệ giao gói (PDR), jitter và khả năng phục hồi thông lượng sau lỗi. Phân bố lưu lượng và mức sử dụng liên kết giúp giải thích chênh lệch hiệu năng.

Cả ba cấu hình dùng Dijkstra để tìm tập đường ngắn nhất. Đối chứng đơn đường chọn tuyến có ID nhỏ nhất khi hòa chi phí. ECMP chia đều miền băm cho các tuyến đủ điều kiện, còn WCMP chia theo dung lượng nút thắt của mỗi tuyến. Mỗi luồng dùng một tuyến cho đến khi nguồn cập nhật tập đường.

**Bộ dữ liệu để viết báo cáo tiếng Việt và làm slide đã đủ 28/28 cấu hình, 1.148 lượt.** Có thể mở trực tiếp trên GitHub mà không cần cài ns-3 hoặc Python.

1. Đọc [đề cương](REPORT_OUTLINE.md), [hướng dẫn viết bằng tiếng Việt](REPORT_PROMPT.md) và [thiết kế thực nghiệm](PROJECT_CONTEXT.md).
2. Kiểm tra [độ phủ](analysis/main/coverage.csv), xem [so sánh ba phương pháp](analysis/main/compare.csv) rồi tra [7 bảng CSV](analysis/main/) theo [mục 3](#3-xem-kết-quả).
3. Xem [phân công thuyết trình cho 4 thành viên](PHAN_CONG_THUYET_TRINH.md) và chọn hình trong [45 biểu đồ PNG](figures/main/flows-120/). Mục 3 dưới đây minh họa cách so sánh hiệu năng ở S3-H2 và giải thích kết quả bằng tỷ trọng lưu lượng. Ba hình minh họa lý thuyết ở mục 3.5 của đề cương do người viết chuẩn bị riêng.

## 1. Chuẩn bị khi muốn tái lập thí nghiệm

### Lần đầu trên máy mới

Dùng Bash trên Linux, trình biên dịch hỗ trợ C++20, GNU Make, ns-3.45 (profile `default`) và Python 3.10. Xem mục 2 trong [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md) để cài công cụ và biên dịch ns-3. Nếu đã có dự án và môi trường Python trên máy, bỏ qua bước này.

Sau khi đăng nhập GitHub bằng tài khoản có quyền truy cập, chạy từng dòng để tải mã vào thư mục mới, tạo môi trường Python và cài thư viện.

```bash
mkdir -p "$HOME/Documents"
git clone https://github.com/Phuc12012005/ns3-multipath-routing.git "$HOME/Documents/data comm"
cd "$HOME/Documents/data comm"
python3 -m venv ~/ns3-env
source ~/ns3-env/bin/activate
python3 -m pip install -r requirements.txt
```

### Biên dịch tại thư mục dự án

Chạy từng dòng để vào thư mục dự án, kích hoạt môi trường Python và biên dịch C++. Nếu đã clone ở vị trí khác, thay đường dẫn trong lệnh `cd`.

```bash
cd "$HOME/Documents/data comm"
source ~/ns3-env/bin/activate
make
```

[Makefile](Makefile) liên kết các thư viện trong `~/ns3/ns-3-dev/build/lib` và tạo `./simulation`. Không cần sao chép mã vào ns-3. Chạy lại `make` sau khi sửa C++ hoặc Makefile. Nếu biên dịch lỗi, gửi phần đầu của lỗi. Nếu mở Terminal mới, chạy lại hai dòng đầu để chương trình tìm thấy thư viện Python và `scripts/analyze_results.py`.

Nếu ns-3 nằm ở vị trí khác, dùng `make NS3_BUILD=/duong/dan/ns-3-dev/build`. Thư mục này phải chứa cả `include/` và `lib/`. Với máy mới, nên thử mạng 8 nút, 3 đường bằng Dijkstra ở [mục 6](#6-kiểm-tra-riêng-khi-cần-chẩn-đoán) trước khi chạy cả S1.

Git bỏ qua `simulation` và `results/`. Các tệp gốc như `mapping.csv`, `timeseries.csv` và `flows.xml` được lưu riêng trên máy chạy mô phỏng. Xem mục 11 của [tài liệu dự án](PROJECT_CONTEXT.md) để biết phạm vi đã đối chiếu. S1 bắt đầu trước khi tạo kho Git. Khi chạy đợt mới, lưu mã commit từ `git rev-parse HEAD` và các tham số cùng dữ liệu gốc.

## 2. Chạy một lệnh cho mỗi kịch bản

Mỗi lệnh chạy một kịch bản rồi gọi Python để kiểm tra và tổng hợp. Khi thực hiện thí nghiệm từ đầu, bắt đầu với S1 và chạy từng lệnh riêng trong Terminal.

```bash
./simulation --scenario=S1
./simulation --scenario=S2
./simulation --scenario=S3
./simulation --scenario=S4
```

| Kịch bản | Điều kiện tự động thay đổi | Cấu hình | Lượt dự kiến |
|---|---|---:|---:|
| S1 | Tải 5–70 Mbps, bước 5 Mbps trên 3 đường 10/20/30 Mbps | 14 | 574 |
| S2 | Thay đổi số đường (2–5) và dung lượng từng nhánh, giữ tải 45 Mbps và tổng dung lượng 60 Mbps | 4 | 164 |
| S3 | Thay đổi mức chênh lệch dung lượng H0–H4 ở tải 45 Mbps và phép thử riêng H2-delay | 6 | 246 |
| S4 | Chuyển tuyến và phục hồi thông lượng ở 8, 15, 30 và 45 Mbps. Lỗi lúc 50 s, thông báo lúc 50,1 s | 4 | 164 |
| **Tổng** | | **28** | **1.148** |

Mỗi cấu hình có 120 luồng UDP. Chương trình dựng lại mạng cho từng lượt. Dijkstra tất định chạy một lần. ECMP và WCMP chạy 20 cặp, cùng seed trong mỗi cặp, lần lượt từ 1 đến 20. Mỗi lượt mô phỏng 100 giây mạng. Thời gian thực tùy máy.

Khi bắt đầu S1, dự kiến thấy `[1/574] S1 P3-5Mbps-Dijkstra-1`, sau đó là ECMP và WCMP. Số trong ngoặc chỉ lượt đang bắt đầu. Sau lượt cuối, chờ Python kiểm tra dữ liệu. Dấu hiệu hoàn tất S1 là `574 run. Đủ bộ 14/14 cấu hình.` và đường dẫn tới `compare.csv`.

## 3. Xem kết quả

Sau khi clone, có thể đọc ngay các bảng đã lưu bằng Bash. Nếu đặt dự án ở nơi khác, thay đường dẫn ở dòng đầu.

```bash
cd "$HOME/Documents/data comm"
cat analysis/main/coverage.csv
grep '^S3,H2,' analysis/main/compare.csv
```

Bảng đầu có 28 dòng dữ liệu. Lệnh cuối chọn riêng H2 và loại H2-delay. Ở H2, thông lượng IP trung bình của ECMP và WCMP lần lượt là 40,54 và 46,09 Mbps. Tải 45 Mbps đặt ở lớp ứng dụng, còn thông lượng IP tính cả tiêu đề IP/UDP.

| Bảng bàn giao | Dùng để tra |
|---|---|
| [coverage.csv](analysis/main/coverage.csv) | Số lượt, ghép cặp và độ phủ |
| [compare.csv](analysis/main/compare.csv) | Mỗi dòng là một cấu hình và chỉ số của ba phương pháp |
| [runs.csv](analysis/main/runs.csv) | Số gói mất, hiệu năng và trạng thái phục hồi của từng lượt |
| [metrics.csv](analysis/main/metrics.csv) | Trung bình, số mẫu hợp lệ, nửa độ rộng khoảng tin cậy 95% và số lượt theo trạng thái |
| [distribution.csv](analysis/main/distribution.csv) | PTD từng đường và từng pha |
| [phase_metrics.csv](analysis/main/phase_metrics.csv) | PDR, JFI, MLU theo pha |
| [timeline.csv](analysis/main/timeline.csv) | Thông lượng IP trung bình từng khoảng 100 ms ở S4 |

**Nếu vừa tự chạy mô phỏng**, xem kết quả mới trong `results/main/<kịch bản>/comparison/`. Các bảng ở đó có cùng tên, riêng `timeline.csv` chỉ có ở S4. Thư mục cha chứa `plan.csv` và dữ liệu gốc trong `runs/`, ví dụ `runs/P3-5Mbps-Dijkstra-1/` ở S1. Thay S1 bằng kịch bản vừa chạy trong ba lệnh sau.

```bash
cat results/main/S1/comparison/coverage.csv
head -n 12 results/main/S1/comparison/compare.csv
grep ',throughput_mbps,' results/main/S1/comparison/compare.csv
```

Lệnh đầu kiểm tra số lượt. Mỗi cấu hình cần có Dijkstra = 1, ECMP = 20, WCMP = 20, `paired=True` và `complete=True`. Lệnh thứ hai xem các dòng đầu của bảng so sánh. Lệnh thứ ba lọc riêng thông lượng theo các mức tải. Gửi phần cuối log, bảng độ phủ và 12 dòng đầu của bảng so sánh để đối chiếu. Nếu xảy ra lỗi, gửi dòng tiến độ gần nhất và thông báo lỗi.

Đọc cột thuật toán ở cùng một dòng để so sánh. Với các chỉ số hiệu năng, Dijkstra có một giá trị đo, ECMP và WCMP dùng trung bình các lượt hợp lệ. Trong bảng chi tiết, đọc trung bình cộng trừ `_ci95`. Khoảng tin cậy để N/A khi chỉ có một mẫu hoặc thuật toán tất định.

- `throughput_mbps` là thông lượng IP nhận được, tính cả header IP/UDP. `delay_ms` và `jitter_ms` đo trễ và biến thiên trễ bằng ms. `pdr_pct` là phần trăm gói đến đích.
- `ptd_all_P1_pct` là tỷ trọng byte IP phân cho P1 tại nguồn trước khi mất gói. Tổng tỷ trọng các đường cùng pha xấp xỉ 100%. `jfi` gần 1 cho thấy tải chuẩn hóa theo dung lượng cân bằng. `mlu_pct` là phần trăm thời gian bận của chiều liên kết bận nhất.

### Đọc kết quả theo câu hỏi nghiên cứu

| Kịch bản | Cách đọc |
|---|---|
| S1 · RQ1 | So sánh thông lượng IP, trễ, PDR và jitter theo tải với đối chứng đơn đường. Tìm mức tải đầu tiên quan sát thấy mất gói và thông lượng IP cao nhất đo được. |
| S2 · RQ2 | So sánh bốn chỉ số đầu cuối trong từng cấu hình. Dùng PTD, JFI và MLU để giải thích. Số đường và dung lượng từng nhánh thay đổi đồng thời. |
| S3 · RQ2 | Đối chiếu hiệu năng H0–H4 với cách chọn tuyến. Xem xác nhận ánh xạ luồng H0 ở mục 11 của [tài liệu dự án](PROJECT_CONTEXT.md). So sánh riêng H2-delay với H2. |
| S4 · RQ3 | Đọc thông lượng trong `timeline.csv`, PDR theo pha trong `phase_metrics.csv`, RT và số lượt từng trạng thái trong `metrics.csv`. Dùng PTD, JFI và MLU theo pha để giải thích. |

### Ví dụ S3-H2 · Hiệu năng thay đổi thế nào khi dùng nhiều đường?

Ba đường có dung lượng 10/20/30 Mbps và tổng tải ứng dụng là 45 Mbps. Bảng dưới lấy từ [bảng chỉ số](analysis/main/metrics.csv). Đối chứng đơn đường chọn P1 và chạy một lượt. ECMP và WCMP mỗi phương pháp chạy 20 lượt. Dấu ± biểu thị nửa độ rộng khoảng tin cậy 95% của trung bình từng phương pháp.

| Chỉ số | Đơn đường | ECMP | WCMP |
|---|---:|---:|---:|
| Thông lượng IP (Mbps) | 9,99 | 40,54 ± 1,06 | 46,09 ± 0,20 |
| Độ trễ trung bình (ms) | 101,71 | 37,22 ± 0,56 | 19,25 ± 3,02 |
| PDR (%) | 21,61 | 87,69 ± 2,30 | 99,70 ± 0,43 |
| Jitter (ms) | 0,136 | 0,040 ± 0,001 | 0,006 ± 0,007 |

Ở H2, hai phương pháp đa đường đều đạt thông lượng và PDR cao hơn, đồng thời có độ trễ và jitter thấp hơn đối chứng chọn P1. Tại S1 với tải 70 Mbps, WCMP vẫn đạt thông lượng cao hơn ECMP nhưng độ trễ cũng cao hơn. Vì vậy cần nêu điều kiện tải khi so sánh. Thông lượng IP tính cả tiêu đề IP và UDP nên có thể cao hơn tốc độ dữ liệu ứng dụng. Các khoảng tin cậy đối xứng theo t Student có thể vượt giới hạn vật lý của PDR hoặc jitter. Đây là khoảng ước lượng cho trung bình, không phải khoảng giá trị đo được.

**Giải thích kết quả H2 bằng phân bố lưu lượng.** Với ba nhánh 10/20/30 Mbps, tỷ trọng dung lượng lý tưởng lần lượt là 16,67%, 33,33% và 50,00%. Để so sánh với PTD đo được, lấy `share_pct` trong `distribution.csv` theo `scenario=S3`, `config_id=H2`, `phase=all` và `flows=120`, rồi đối chiếu theo `path_id` và `algorithm`. Biểu đồ PTD mặc định chỉ có các phương pháp đã mô phỏng. Khi trình bày báo cáo, thêm cột lý tưởng cạnh hai cột ECMP và WCMP hoặc dùng bảng dưới đây. Các giá trị thực đo là trung bình 20 lượt mỗi phương pháp, làm tròn đến hai chữ số thập phân.

| Đường | Tỷ trọng dung lượng lý tưởng | PTD của ECMP | PTD của WCMP |
|---|---:|---:|---:|
| P1 | 16,67% | 33,92% | 16,96% |
| P2 | 33,33% | 33,04% | 33,21% |
| P3 | 50,00% | 33,04% | 49,83% |

### Chuyển tuyến và phục hồi thông lượng ở S4

**Ba pha S4.** Trước lỗi (`pre`), cả ba đường hoạt động. Trong 100 ms chờ thông báo (`gap`), nguồn vẫn dùng ánh xạ cũ. Từ 50,1 s (`post`), nguồn phải ngừng phân byte mới cho P1. Biểu đồ PTD mặc định thể hiện `pre` và `post`. Đọc thêm `gap` từ bảng. Chỉ các lượt `recovered` được tính vào RT trung bình. Báo cáo riêng số lượt `timeout`, `uninterrupted` và `no_baseline`. Xem quy ước ở mục 6 của [tài liệu dự án](PROJECT_CONTEXT.md). Đọc RT cùng thông lượng trước lỗi và PDR sau cập nhật vì mỗi lượt dùng ngưỡng phục hồi riêng.

## 4. Tiếp tục hoặc chạy lại

Nếu bị ngắt giữa chừng hoặc Python tổng hợp lỗi, khắc phục lỗi rồi tiếp tục với cùng bản mô phỏng, tham số và thư mục.

```bash
./simulation --scenario=S1 --resume
```

Chương trình đối chiếu `plan.csv`, bỏ qua các lượt đã lưu đủ tệp và chạy lại lượt bị ngắt. Dữ liệu dở dang trong `.pending-*` được bỏ qua. Nếu tất cả lượt đã lưu, chương trình chuyển sang bước tổng hợp. Tránh mở hai tiến trình cùng ghi một thư mục. Kế hoạch chỉ kiểm tra tham số, không xác minh phiên bản mã nguồn.

Nếu đã có bảng so sánh hoặc đã thay đổi mã mô phỏng, dùng thư mục mới để giữ riêng kết quả. Ví dụ sau lưu vào `results/repeat/S1`. Khi tiếp tục bộ này, giữ nguyên `--output` và thêm `--resume`.

```bash
./simulation --scenario=S1 --output=results/repeat/S1
```

## 5. Vẽ biểu đồ khi cần

Chạy từng lệnh từ thư mục dự án sau khi đã cài các thư viện ở mục 1. Mỗi thư mục đầu ra phải mới. Giữ nguyên `analysis/main/` và `figures/main/` vì hai thư mục này đã chứa bộ bàn giao. Để vẽ lại từ bảng trên GitHub, chỉ cần Python.

```bash
cd "$HOME/Documents/data comm"
source ~/ns3-env/bin/activate
python3 scripts/plot_results.py --input analysis/main --output results/plots
ls results/plots/flows-120
```

Dự kiến có 45 PNG. Nếu đã tự chạy riêng S1, có thể vẽ từ bảng của kịch bản đó.

```bash
python3 scripts/plot_results.py --input results/main/S1/comparison --output results/plots-S1
ls results/plots-S1/flows-120
```

Sau khi chạy cả bốn kịch bản, có thể tổng hợp chung để đối chiếu đủ 28 cấu hình và vẽ các biểu đồ mặc định. Hai lệnh sau yêu cầu dữ liệu gốc trong `results/main/` trên máy chạy mô phỏng. Kiểm tra `results/analysis-new/coverage.csv` trước khi vẽ.

```bash
python3 scripts/analyze_results.py --input results/main --output results/analysis-new
python3 scripts/plot_results.py --input results/analysis-new --output results/plots-new
```

## 6. Kiểm tra riêng khi cần chẩn đoán

Chế độ `check` dùng mạng 8 nút, ba đường đều 10 Mbps. S1 dùng ba đường 10/20/30 Mbps. Các lệnh kiểm tra bên dưới là tùy chọn, dữ liệu được lưu riêng. Với S1–S4, thêm `--algorithm` để chỉ chạy một lượt, ví dụ `./simulation --scenario=S3 --profile=H0 --algorithm=ECMP --run=1 --output=results/pilot/h0-e`. Dùng `./simulation --PrintHelp` để xem tham số.

```bash
./simulation --scenario=check --algorithm=Dijkstra --load=5 --output=results/test5
cat results/test5/summary.csv
cat results/test5/paths.csv
```

Gửi phần cuối log build, hai bảng trên và thông báo lỗi nếu có. Mỗi lần chạy dùng thư mục mới. Nếu đã có `results/test5`, đổi tên trong cả ba lệnh. Giữ các lần chạy lặp cùng khóa ở những tập dữ liệu tách biệt.

Các mốc **đã đo trước refactor** cho 120 luồng, 3 nhánh 10 Mbps, 5 ms mỗi link:

| Đại lượng | Giá trị đối chiếu | Cách đọc |
|---|---:|---|
| tx / rx / lost | 59.205 / 59.205 / 0 | Gói gửi, nhận, mất. Tổng nhận và mất phải bằng gửi |
| throughput_mbps | 5,136797 | Mbps ở lớp IP, gồm 28 byte IP/UDP ngoài 1.024 byte payload |
| delay_ms | 17,5296 | Trễ trung bình qua 3 link, tính bằng ms |
| pdr_pct | 100 | Phần trăm gói đến đích |
| jitter_ms | 0 | Không có biến thiên trễ ở mốc này |
| share_pct | 100 / 0 / 0 | Tỷ lệ byte IP phân cho P1, P2, P3 trước khi rơi gói |
| jfi | 0,333333 | Chỉ dùng 1 trong 3 nhánh bằng dung lượng |
| mlu_pct | 51,4649 | Phần trăm thời gian bận của chiều link bận nhất |
| recovery_ms | N/A | Không có sự cố ở chế độ check |

Hai phép thử bổ sung cho một đường và quá tải. Tải 15 Mbps vượt dung lượng P1 nên mất gói và trễ tăng là hợp lý. Mốc cũ ở 15 Mbps là 9,989705 Mbps IP và PDR 64,8252%.

```bash
./simulation --scenario=check --paths=1 --load=5 --output=results/one-path
./simulation --scenario=check --load=15 --output=results/test15
```

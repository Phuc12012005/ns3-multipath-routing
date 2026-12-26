# So sánh Dijkstra, ECMP và WCMP trên ns-3.45

Dự án so sánh định tuyến đơn đường (Dijkstra), chia đều theo luồng (ECMP) và chia theo dung lượng đường đi (WCMP) trong mạng IP có dây. Mỗi lệnh S1–S4 chạy toàn bộ một kịch bản. Chương trình C++ chạy lần lượt từng cấu hình rồi gọi Python để kiểm tra và tổng hợp. Xem [thiết kế thí nghiệm và tiến độ kiểm chứng](PROJECT_CONTEXT.md) để phân biệt số liệu đã đo với giá trị kỳ vọng.

## 1. Chuẩn bị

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

Git bỏ qua `simulation`, `results/`, `analysis/` và `figures/`. Sao lưu riêng dữ liệu cần giữ. Khi lưu kết quả, ghi kèm mã commit từ `git rev-parse HEAD` và các tham số đã dùng để có thể tái lập thí nghiệm.

## 2. Chạy một lệnh cho mỗi kịch bản

Bắt đầu với S1. Chạy các lệnh riêng trong Terminal, không cần gõ từng thuật toán hay từng seed.

```bash
./simulation --scenario=S1
./simulation --scenario=S2
./simulation --scenario=S3
./simulation --scenario=S4
```

| Kịch bản | Điều kiện tự động thay đổi | Cấu hình | Lượt dự kiến |
|---|---|---:|---:|
| S1 | Tải 5–70 Mbps, bước 5 Mbps trên 3 đường 10/20/30 Mbps | 14 | 574 |
| S2 | 2, 3, 4 và 5 đường, cùng tải 45 Mbps, tổng dung lượng 60 Mbps | 4 | 164 |
| S3 | H0–H4 và phép thử riêng H2-delay, tải 45 Mbps | 6 | 246 |
| S4 | Tải 8, 15, 30 và 45 Mbps, lỗi lúc 50 s, thông báo lúc 50,1 s | 4 | 164 |
| **Tổng** | | **28** | **1.148** |

Mỗi cấu hình có 120 luồng UDP. Chương trình dựng lại mạng cho từng lượt. Dijkstra tất định chạy một lần. ECMP và WCMP chạy 20 cặp, cùng seed trong mỗi cặp, lần lượt từ 1 đến 20. Mỗi lượt mô phỏng 100 giây mạng. Thời gian thực tùy máy.

Khi bắt đầu S1, dự kiến thấy `[1/574] S1 P3-5Mbps-Dijkstra-1`, sau đó là ECMP và WCMP. Số trong ngoặc chỉ lượt đang bắt đầu. Sau lượt cuối, chờ Python kiểm tra dữ liệu. Dấu hiệu hoàn tất S1 là `574 run. Đủ bộ 14/14 cấu hình.` và đường dẫn tới `compare.csv`.

## 3. Xem kết quả

Thay S1 bằng S2, S3 hoặc S4 để xem kịch bản tương ứng.

```bash
cat results/main/S1/comparison/coverage.csv
head -n 12 results/main/S1/comparison/compare.csv
grep ',throughput_mbps,' results/main/S1/comparison/compare.csv
```

Lệnh đầu kiểm tra số lượt. Mỗi cấu hình cần có Dijkstra = 1, ECMP = 20, WCMP = 20, `paired=True` và `complete=True`. Lệnh thứ hai xem các dòng đầu của bảng so sánh. Lệnh thứ ba lọc riêng thông lượng theo các mức tải. Gửi phần cuối log, bảng độ phủ và 12 dòng đầu của bảng so sánh để đối chiếu. Nếu xảy ra lỗi, gửi dòng tiến độ gần nhất và thông báo lỗi.

| Tệp trong `results/main/S1/` | Nội dung |
|---|---|
| `plan.csv` | Kế hoạch, khóa và thư mục của từng lượt |
| `runs/P3-5Mbps-Dijkstra-1/` | Ví dụ một lượt có summary.csv, mapping.csv, paths.csv, links.csv, phases.csv, timeseries.csv, events.csv và flows.xml |
| `comparison/compare.csv` | Mỗi dòng là một cấu hình và chỉ số, ba cột cuối là Dijkstra, ECMP, WCMP |
| `comparison/coverage.csv` | Số lượt, ghép cặp và độ phủ |
| `comparison/runs.csv` | Dữ liệu từng lượt |
| `comparison/metrics.csv` | Trung bình, số mẫu hợp lệ, nửa độ rộng khoảng tin cậy 95% và số lượt theo trạng thái phục hồi |
| `comparison/distribution.csv` | PTD từng đường và từng pha |
| `comparison/phase_metrics.csv` | PDR, JFI, MLU theo pha |

Đọc cột thuật toán ở cùng một dòng để so sánh. Với các chỉ số hiệu năng, Dijkstra có một giá trị đo, ECMP và WCMP dùng trung bình các lượt hợp lệ. Trong bảng chi tiết, đọc trung bình cộng trừ `_ci95`. Khoảng tin cậy để N/A khi chỉ có một mẫu hoặc thuật toán tất định.

- `throughput_mbps` là thông lượng IP nhận được, tính cả header IP/UDP. `delay_ms` và `jitter_ms` đo trễ và biến thiên trễ bằng ms. `pdr_pct` là phần trăm gói đến đích.
- `ptd_all_P1_pct` là tỷ trọng byte IP phân cho P1 tại nguồn trước khi mất gói. Tổng tỷ trọng các đường cùng pha xấp xỉ 100%. `jfi` gần 1 cho thấy tải chuẩn hóa theo dung lượng cân bằng. `mlu_pct` là phần trăm thời gian bận của chiều liên kết bận nhất.
- Ở S3-H0, Python kiểm tra ánh xạ từng luồng ECMP và WCMP trùng nhau khi cùng seed. Ở H2, tỷ lệ kỳ vọng dài hạn lần lượt là 1:1:1 và 1:2:3. Tách H2-delay khi đánh giá ảnh hưởng của băng thông.
- S4 có thêm `comparison/timeline.csv`. So sánh PTD trước lỗi và sau thông báo. Từ 50,1 s, P1 phải nhận 0 byte mới tại nguồn. `recovery_ms` chỉ lấy trung bình những lượt có trạng thái `recovered`. Đọc kèm số lượt `recovered`, `timeout`, `uninterrupted` và `no_baseline`. Không gán timeout bằng 0. Quy tắc đo chi tiết nằm ở mục 6 của [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md).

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

Có thể vẽ ngay sau một kịch bản. Thư mục đầu ra phải mới.

```bash
python3 scripts/plot_results.py --input results/main/S1/comparison --output figures/S1
ls figures/S1/flows-120
```

Sau khi chạy cả bốn kịch bản, có thể tổng hợp chung để đối chiếu đủ 28 cấu hình và vẽ toàn bộ biểu đồ. Hai lệnh này chỉ dùng dữ liệu đã lưu.

```bash
python3 scripts/analyze_results.py --input results/main --output analysis/main
python3 scripts/plot_results.py --input analysis/main --output figures/main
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

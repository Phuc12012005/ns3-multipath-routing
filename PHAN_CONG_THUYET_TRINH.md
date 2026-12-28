# Phân công thuyết trình theo 4 phần độc lập

**Đề tài** · Đánh giá hiệu năng định tuyến đa đường với ECMP và WCMP trong mạng IP có dây bằng mô phỏng ns-3

**Trọng tâm** · Đánh giá hiệu năng truyền dữ liệu khi mạng sử dụng các cách chọn đường khác nhau. Nhóm đo thông lượng, độ trễ, tỷ lệ giao gói và jitter tại đầu cuối, sau đó dùng mức phân tải và mức sử dụng liên kết để giải thích kết quả. Khi một liên kết bị ngắt, nhóm đánh giá thêm khả năng phục hồi thông lượng.

Mỗi thành viên tự học, soạn slide, trình bày một lượt và phụ trách câu hỏi về phần của mình. Ghép slide theo thứ tự dưới đây. Số slide và thời lượng là gợi ý cho bài nói 15 phút.

| Người nói | Phần phụ trách | Slide | Thời gian | Độ khó |
|---|---|---|---|---|
| TV1 | I. Bài toán đánh giá hiệu năng định tuyến đa đường | 1–2 | 2 phút | Vừa sức |
| TV2 | II. Tìm đường ngắn nhất và chọn tuyến theo luồng | 3–5 | 4 phút | **Khó nhì** |
| TV3 | III. Thiết lập mô phỏng và cách đánh giá | 6–8 | 4 phút | Vừa sức |
| TV4 | IV. Kết quả thực nghiệm, thảo luận và kết luận | 9–13 | 5 phút | **Khó nhất** |

**Quy ước khi ghép bài.** TV1 đặt câu hỏi. TV2 dùng số liệu giả định để tính tay. TV3 cho biết nhóm đã đo những gì và đo thế nào. TV4 dùng kết quả thực đo trả lời câu hỏi của TV1. Phần IV của bài nói gộp phần IV và V trong [đề cương báo cáo](REPORT_OUTLINE.md).

## I. TV1 · Bài toán đánh giá hiệu năng định tuyến đa đường

**Nhiệm vụ** · Giải thích vì sao một mạng có nhiều tuyến đến cùng đích cần được đánh giá cả khi hoạt động bình thường lẫn khi mất một liên kết.

### Slide 1 · Có ba đường đến đích, dùng nhiều đường cải thiện hiệu năng đến mức nào?

Vẽ ba đường từ S đến D có dung lượng 10, 20 và 30 Mbps. Nguồn gửi tổng cộng 45 Mbps. Nếu chỉ chọn P1, nguồn chỉ khai thác được đường 10 Mbps. Nếu dùng nhiều đường, đích sẽ nhận được bao nhiêu dữ liệu, phải chờ bao lâu và mất bao nhiêu gói? Đó là điều nhóm đo bằng ns-3.

### Slide 2 · Ba câu hỏi nhóm cần trả lời

1. **RQ1** · Khi tải tăng, thông lượng IP, độ trễ, PDR và jitter của ECMP và WCMP thay đổi thế nào so với định tuyến đơn đường?
2. **RQ2** · Khi cấu hình đường đi thay đổi, hiệu năng của ECMP và WCMP khác nhau ra sao và cách chọn tuyến theo luồng giải thích được gì?
3. **RQ3** · Sau sự cố liên kết, mỗi phương pháp chuyển tuyến và phục hồi thông lượng như thế nào?

Giới hạn đề tài trong mạng IP có dây với các nhánh độc lập và các luồng UDP cùng tốc độ. Nhóm so sánh ECMP với WCMP, dùng Dijkstra đơn đường làm đối chứng.

**Cần học** · Phân biệt lưu lượng gửi vào với dung lượng đường đi, chi phí định tuyến với tốc độ liên kết, và hiểu vai trò của nút thắt cổ chai. Đọc [đề cương, mục 1.1–1.3](REPORT_OUTLINE.md).

**Tự luyện phản biện** · Vì sao các đường cùng chi phí nhưng khác dung lượng? Nhóm quy định mỗi liên kết có chi phí 1. Ba đường cùng có ba liên kết nên cùng chi phí 3. Tốc độ truyền được đặt riêng cho từng nhánh.

**Chuyển lời** · “Trước khi so sánh hiệu năng, chúng ta cần biết mạng tìm được những tuyến nào và chọn tuyến cho mỗi luồng ra sao.”

## II. TV2 · Tìm đường ngắn nhất và chọn tuyến theo luồng

**Nhiệm vụ** · Tự tính được đường đi của một luồng và tỷ lệ phân tải kỳ vọng. Phần này khó nhì vì phải giải thích được cả quy tắc chọn đường lẫn cách băm luồng. Chỉ dùng ví dụ lý thuyết trên slide 3–5.

### Slide 3 · Từ tập đường ngắn nhất đến tuyến của từng luồng

1. **Tìm đường.** Cả ba cấu hình đều dùng Dijkstra từ đích D để tính khoảng cách ngắn nhất và xác định các nhánh đủ điều kiện tại S. Ban đầu, P1, P2 và P3 cùng có chi phí 3.
2. **Chọn tuyến.** Cấu hình đơn đường lấy tuyến có ID nhỏ nhất là P1 cho mọi luồng. Đây là quy tắc phá hòa của nhóm. ECMP và WCMP giữ cả ba tuyến để chọn riêng cho từng luồng. Nguồn quyết định nhánh đi, các bộ định tuyến trung gian chuyển tiếp theo tuyến tĩnh.
3. **Cập nhật khi có lỗi.** Khi S được báo P1 bị ngắt, tập đường ngắn nhất còn P2 và P3. Đơn đường chọn P2. ECMP và WCMP tính lại cách gán luồng trên hai tuyến còn lại.

### Slide 4 · ECMP và WCMP gán một luồng vào đường nào?

Vẽ hai thanh từ 0 đến dưới 1. Nguồn băm năm trường gồm IP nguồn, IP đích, cổng nguồn, cổng đích và giao thức. Khi tập đường và seed giữ nguyên, các gói cùng luồng đi cùng đường.

- **ECMP** chia đều miền băm cho ba đường. Đặt vạch chia tại 1/3 và 2/3.
- **WCMP** dùng trọng số bằng dung lượng nút thắt từng đường chia tổng dung lượng. Với 10/20/30 Mbps, tỷ lệ là 1:2:3. Đặt vạch chia tại 1/6 và 1/2.
- Đánh dấu **0,25** trên cả hai thanh. Cùng giá trị băm này, ECMP chọn P1 còn WCMP chọn P2. Trọng số WCMP trong bài là tĩnh. Khi nguồn nhận thông báo lỗi, hai phương pháp chia lại miền băm trên các đường còn hoạt động và giữ nguyên seed.

### Slide 5 · Tính tay với tải ứng dụng 45 Mbps

| Phân phối lý thuyết, bỏ qua tiêu đề và sai lệch băm | P1 · 10 Mbps | P2 · 20 Mbps | P3 · 30 Mbps |
|---|---:|---:|---:|
| Tải kỳ vọng ECMP | 15 Mbps | 15 Mbps | 15 Mbps |
| Tải kỳ vọng WCMP | 7,5 Mbps | 15 Mbps | 22,5 Mbps |
| Tải chia dung lượng với ECMP | 150% | 75% | 50% |
| Tải chia dung lượng với WCMP | 75% | 75% | 75% |

Mức 150% biểu thị tải được giao cho P1 so với dung lượng của nó. Nếu tình trạng này kéo dài, hàng đợi có thể đầy, gói phải chờ lâu hơn hoặc bị loại. Từ đó dự đoán ECMP có thể có trễ cao hơn và PDR thấp hơn WCMP ở cấu hình này. TV4 sẽ đối chiếu dự đoán với số đo.

**Cần học** · Đọc [đề cương, mục 2.1–2.7](REPORT_OUTLINE.md) và [quy tắc chọn đường ở mục 3](PROJECT_CONTEXT.md). Có thể tra `Shortest`, `Configure` và `RouteOutput` trong [mã định tuyến](scratch/multipath/routing.h) để phân biệt tìm đường, gán luồng và chuyển gói. Tập vẽ hai thanh và tính bằng tay.

**Tự luyện phản biện** · Với 120 luồng, ECMP có chắc chia đúng 40 luồng mỗi đường? Mỗi đường chiếm một phần ba miền băm. Số giá trị băm thực tế rơi vào từng khoảng có thể lệch khỏi 40.

**Chuyển lời** · “Đó là tỷ lệ kỳ vọng. Nhóm đã thiết kế mô phỏng thế nào để biết tải thực sự đi đâu và bao nhiêu gói đến đích?”

## III. TV3 · Thiết lập mô phỏng và cách đánh giá

**Nhiệm vụ** · Trình bày sơ đồ mạng, điều kiện thí nghiệm và cách đọc các phép đo. Tập trung vào ba hình hoặc bảng sau. Để TV4 nhận xét kết quả.

### Slide 6 · Nhóm dựng mạng và tạo lưu lượng ra sao?

Vẽ một nguồn S, một đích D và sáu bộ định tuyến. S và D xuất hiện trên cả ba dòng nhưng mỗi bên chỉ là một nút chung.

```text
P1    S ── R1 ── R2 ── D
P2    S ── R3 ── R4 ── D
P3    S ── R5 ── R6 ── D
```

ns-3.45 mô phỏng mạng bằng C++. Python tổng hợp số liệu và vẽ biểu đồ. Chia tổng tải cho 120 luồng UDP cùng tốc độ. Mỗi gói mang 1.024 byte dữ liệu ứng dụng. Mặc định mỗi liên kết trễ 5 ms, hàng đợi DropTail chứa 100 gói. Mô phỏng 100 giây, phát từ giây 1 đến trước giây 98, dành 2 giây cuối để nhận gói đang truyền.

### Slide 7 · Bốn kịch bản kiểm tra điều gì?

| Kịch bản | Điều kiện khảo sát | Số cấu hình |
|---|---|---:|
| S1 | Tăng tải 5–70 Mbps, bước 5 Mbps, giữ ba đường 10/20/30 Mbps | 14 |
| S2 | Đổi số đường từ 2 đến 5 và dung lượng từng nhánh, giữ tổng 60 Mbps và tải 45 Mbps | 4 |
| S3 | Giữ tải 45 Mbps, đổi độ chênh dung lượng từ H0 đến H4. H2-delay thử riêng ảnh hưởng của trễ | 6 |
| S4 | Ba đường 10/10/30 Mbps, ngắt R1–R2 lúc 50 s, báo cho nguồn lúc 50,1 s. Thử tải 8, 15, 30, 45 Mbps | 4 |

Một cấu hình có 1 lượt Dijkstra tất định, 20 lượt ECMP và 20 lượt WCMP. Mỗi cặp ECMP/WCMP dùng cùng seed để so sánh trên cùng giá trị băm. Tổng cộng 28 × 41 = 1.148 lượt.

### Slide 8 · Tám chỉ số được đo ở đâu?

| Câu hỏi | Chỉ số và cách hiểu |
|---|---|
| Đích nhận được gì? | FlowMonitor đo **Throughput** là thông lượng IP nhận được (Mbps), **Delay** là độ trễ trung bình (ms), **PDR** là tỷ lệ gói đến đích (%) và **Jitter** là biến thiên độ trễ giữa các gói liên tiếp trong cùng luồng (ms). |
| Vì sao hiệu năng khác nhau? | **PTD** là phần trăm byte IP được giao cho từng đường tại nguồn trước hàng đợi. **JFI** càng gần 1 thì tải chia cho dung lượng càng đồng đều. **MLU** là tỷ lệ thời gian bận của chiều liên kết bận nhất. |
| Khi nào phục hồi? | **RT** tính bằng ms từ lúc lỗi đến đầu chuỗi ba khoảng 100 ms liên tiếp, mỗi khoảng đạt ít nhất 90% thông lượng trung bình của chính lượt đó trong 10 giây trước lỗi. |

**Cần học** · Đọc [mục 4–7 của tài liệu dự án](PROJECT_CONTEXT.md) và [bảng độ phủ](analysis/main/coverage.csv). Biết tra công thức nếu được hỏi. Khi nói, chỉ cần chỉ ra điểm đo và ý nghĩa của từng nhóm chỉ số.

**Tự luyện phản biện** · Vì sao cần bộ đếm riêng ngoài FlowMonitor? FlowMonitor cho biết gói nào đến đích. Muốn biết nhánh nào được giao bao nhiêu byte trước khi mất gói, nhóm phải đếm tại nguồn. Mức bận của từng liên kết cũng cần được theo dõi riêng.

**Chuyển lời** · “Từ bốn kịch bản và các phép đo này, nhóm thu được những kết quả nào?”

## IV. TV4 · Kết quả thực nghiệm, thảo luận và kết luận

**Nhiệm vụ** · Dùng một hình hoặc bảng cho từng kịch bản, giải thích một phát hiện chính và chốt ba câu hỏi mở đầu. Đây là phần khó nhất vì cần giải thích cả những trường hợp các chỉ số cho thứ tự khác nhau. Ưu tiên thời gian cho S3 và S4.

Các số đo ECMP và WCMP là trung bình 20 lượt mỗi phương pháp, trừ các số đếm lượt. Đối chứng đơn đường có một lượt tất định. Tra [bảng so sánh](analysis/main/compare.csv), [phân tải từng đường](analysis/main/distribution.csv) và [chỉ số theo pha](analysis/main/phase_metrics.csv).

### Slide 9 · S1 (RQ1) — Khi nào bắt đầu quan sát thấy mất gói? · 45 giây

Dùng [biểu đồ thông lượng S1](figures/main/flows-120/S1_throughput_mbps.png) và ghi thêm ba mốc từ [số gói mất từng lượt](analysis/main/runs.csv). Trong các mức đã thử, Dijkstra bắt đầu có mất gói ở 10 Mbps (1/1), ECMP ở 25 Mbps (3/20), WCMP ở 40 Mbps (1/20). Bước tải 5 Mbps chỉ cho biết mức đầu tiên quan sát được.

Nêu đánh đổi ở tải 70 Mbps. WCMP đạt 59,57 Mbps so với 53,63 Mbps của ECMP, nhưng trễ trung bình cũng cao hơn, 53,52 ms so với 45,40 ms.

### Slide 10 · S2 (RQ2) — Khi có hai đường 15 và 45 Mbps, đích nhận được bao nhiêu gói? · 40 giây

Dùng [biểu đồ PDR của S2](figures/main/flows-120/S2_pdr_pct.png). Ở tải 45 Mbps với hai đường, PDR đạt 82,24% với ECMP và 99,74% với WCMP. Để giải thích, nhánh nhỏ chiếm 25% dung lượng nhưng nhận 50,17% tải với ECMP và 25,58% với WCMP. Số đường và dung lượng từng nhánh cùng thay đổi nên chưa tách được ảnh hưởng riêng của số đường.

### Slide 11 · S3 (RQ2) — Chọn tuyến khác nhau làm thay đổi hiệu năng thế nào? · 75 giây

H0 có ba đường 20 Mbps. Nhóm đối chiếu 2.400 ánh xạ luồng và thấy ECMP, WCMP chọn đường giống nhau. Đến H2, dùng bảng dưới đây để trở lại ví dụ mở đầu.

| H2, tải 45 Mbps, ba đường 10/20/30 Mbps | Đơn đường | ECMP | WCMP |
|---|---:|---:|---:|
| Thông lượng IP (Mbps) | 9,99 | 40,54 | 46,09 |
| Độ trễ trung bình (ms) | 101,71 | 37,22 | 19,25 |
| PDR (%) | 21,61 | 87,69 | 99,70 |
| Jitter (ms) | 0,136 | 0,040 | 0,006 |

Ở H2, cả hai phương pháp đa đường đều đạt thông lượng cao hơn và độ trễ thấp hơn đối chứng chỉ dùng P1. Để giải thích chênh lệch giữa ECMP và WCMP, trở lại P1. Đường này chiếm 16,67% dung lượng, nhận 33,92% số byte với ECMP và 16,96% với WCMP. JFI lần lượt là 0,8123 và 0,9762. Kết quả đơn đường phụ thuộc vào việc chọn P1 khi hòa chi phí.

### Slide 12 · S4 (RQ3) — Phục hồi nhiều lượt hơn có đồng nghĩa với giao được nhiều gói hơn? · 100 giây

Trong 100 ms chờ thông báo, nguồn vẫn dùng ánh xạ cũ. Sau cập nhật, P1 nhận 0% tải mới. Ở 45 Mbps, ECMP chia khoảng 50%/50% cho P2/P3, WCMP chia khoảng 26%/74%. Hai đường còn lại có dung lượng 10 và 30 Mbps.

| Tải | ECMP phục hồi | WCMP phục hồi | PDR sau cập nhật của ECMP | PDR sau cập nhật của WCMP |
|---|---:|---:|---:|---:|
| 30 Mbps | 4/20 | 20/20 | 82,24% | 99,74% |
| 45 Mbps | 17/20 | 4/20 | 71,42% | 86,01% |

Các lượt còn lại ở hai mức này đều hết thời gian mà chưa đạt ngưỡng. Ở 8 và 15 Mbps, cả hai phương pháp đều phục hồi 20/20 lượt.

**Giải thích mức 45 Mbps.** Trước lỗi, thông lượng trung bình của ECMP là 35,24 Mbps và WCMP là 45,30 Mbps. Lấy 90% hai số trung bình để minh họa, ta được khoảng 31,72 và 40,77 Mbps. Sau lỗi chỉ còn 40 Mbps dung lượng danh định. WCMP khó đạt lại mốc cao của chính mình dù vẫn giao được tỷ lệ gói lớn hơn. Khi xác định từng lượt, nhóm dùng mốc riêng của lượt đó.

### Slide 13 · Kết luận và giới hạn · 40 giây

1. **Hiệu năng đầu cuối.** Ở H2, ECMP và WCMP đều cải thiện thông lượng, PDR, độ trễ và jitter so với đối chứng chọn P1. Ở tải 70 Mbps trong S1, WCMP đạt thông lượng cao hơn ECMP nhưng độ trễ cũng cao hơn.
2. **Ảnh hưởng của cấu hình đường.** Ở H0, hai cách chọn cùng tuyến cho từng luồng. Ở H2, WCMP giao ít lưu lượng hơn cho đường 10 Mbps, giúp giảm nguy cơ nghẽn trên đường này.
3. **Sự cố.** Cần đọc số lượt phục hồi cùng mốc trước lỗi và hiệu năng sau cập nhật. Thông báo lỗi được đặt sẵn 100 ms nên thí nghiệm không đo thời gian hội tụ của giao thức định tuyến.

**Cần học** · Đọc [đề cương, phần IV–V](REPORT_OUTLINE.md) và [ghi chú phân tích ở mục 11](PROJECT_CONTEXT.md). Tập nói mỗi kết quả theo thứ tự điều kiện đo, con số, nguyên nhân và giới hạn.

**Tự luyện phản biện** · Vì sao tải 45 Mbps mà WCMP đạt 46,09 Mbps ở H2? Tải đặt tại ứng dụng chỉ tính dữ liệu bên trong gói UDP. Thông lượng IP đo ở đích còn tính tiêu đề IP và UDP.

# Phân công thuyết trình theo 4 phần độc lập

**Đề tài** · Đánh giá hiệu năng định tuyến đa đường với ECMP và WCMP trong mạng IP có dây bằng mô phỏng ns-3

**Tên trong báo cáo tiếng Anh** · Performance Evaluation of ECMP and WCMP Multipath Routing in Wired IP Networks Using ns-3

**Trọng tâm** · Đánh giá hiệu năng truyền dữ liệu khi mạng sử dụng các cách chọn đường khác nhau. Nhóm đo thông lượng, độ trễ, tỷ lệ giao gói và jitter tại đầu cuối, sau đó dùng mức phân tải và mức sử dụng liên kết để giải thích kết quả. Khi một liên kết bị ngắt, nhóm đánh giá thêm khả năng phục hồi thông lượng.

Mỗi thành viên tự học, soạn slide, trình bày một lượt và phụ trách câu hỏi về phần của mình. Ghép slide theo thứ tự dưới đây. Số slide và thời lượng là gợi ý cho bài nói 15 phút.

| Người nói | Phần phụ trách | Slide | Thời gian | Độ khó |
|---|---|---|---|---|
| TV1 | I. Bài toán, sơ đồ mạng và câu hỏi nghiên cứu | 1–2 | 2 phút 30 giây | Vừa sức |
| TV2 | II. Tìm đường ngắn nhất và chọn tuyến theo luồng | 3–5 | 3 phút 30 giây | **Khó nhì** |
| TV3 | III. Thiết kế thí nghiệm và cách đo hiệu năng | 6–8 | 3 phút 30 giây | Vừa sức |
| TV4 | IV. Kết quả S1–S4, thảo luận và kết luận | 9–13 | 5 phút 30 giây | **Khó nhất** |

### Mỗi người đọc phần nào trong báo cáo tiếng Anh?

| Người nói | Mục cần đọc trong [đề cương](REPORT_OUTLINE.md) | Nội dung tự chuẩn bị |
|---|---|---|
| TV1 | I. Introduction và 3.2 của III. Simulation Setup | Sơ đồ 8 nút, ví dụ mở bài và ba câu hỏi nghiên cứu |
| TV2 | II. Background and Routing Methods, mục 2.1–2.7 | Hai thanh miền băm, ví dụ chọn tuyến và bảng tính tải lý thuyết |
| TV3 | III. Simulation Setup, mục 3.1 và 3.3–3.5 | Bảng điều kiện S1–S4, cách đo tám chỉ số và trục thời gian sự cố |
| TV4 | IV. Results and Discussion, mục 4.1–4.5 và V. Conclusion | Hình hoặc bảng thực đo cho từng kịch bản và ba câu trả lời theo thứ tự RQ1–RQ3 |

**Khi ghép bài**, dùng cùng một ví dụ trên slide 1, 5 và 11. TV1 vẽ mạng và đặt bài toán 45 Mbps. TV2 tính tải kỳ vọng trên từng nhánh. TV3 giải thích cách đo tại nguồn, liên kết và đích. TV4 đối chiếu dự đoán với số đo H2. Sơ đồ mạng ở mục 3.2 của [đề cương](REPORT_OUTLINE.md) được đưa lên phần I của bài nói. TV4 trình bày cả phần IV và V của báo cáo.

## I. TV1 · Bài toán, sơ đồ mạng và câu hỏi nghiên cứu

**Nhiệm vụ** · Giải thích vì sao một mạng có nhiều tuyến đến cùng đích cần được đánh giá cả khi hoạt động bình thường lẫn khi mất một liên kết.

### Slide 1 · Có ba đường đến đích, dùng nhiều đường cải thiện hiệu năng đến mức nào?

Đặt tên đề tài và vẽ mô hình cơ sở gồm một nguồn S, một đích D và sáu bộ định tuyến. S và D dùng chung cho ba nhánh. Dung lượng ghi trên hình là của ví dụ S3-H2.

```text
P1    S ── R1 ── R2 ── D     10 Mbps
P2    S ── R3 ── R4 ── D     20 Mbps
P3    S ── R5 ── R6 ── D     30 Mbps
```

**Mở bài** · “Nguồn gửi 45 Mbps. Nếu mọi luồng cùng đi qua P1 thì mạng chỉ khai thác được đường 10 Mbps. Nếu dùng cả ba đường, đích nhận được bao nhiêu dữ liệu, gói phải chờ bao lâu và tỷ lệ giao thành công là bao nhiêu? Nếu P1 bị ngắt, thông lượng có phục hồi được không?”

### Slide 2 · Ba câu hỏi nhóm cần trả lời

1. **RQ1** · Khi tải tăng, thông lượng IP, độ trễ, PDR và jitter của ECMP và WCMP thay đổi thế nào so với định tuyến đơn đường?
2. **RQ2** · Khi cấu hình đường đi thay đổi, hiệu năng của ECMP và WCMP khác nhau ra sao và cách chọn tuyến theo luồng giải thích được gì?
3. **RQ3** · Sau sự cố liên kết, mỗi phương pháp chuyển tuyến và phục hồi thông lượng như thế nào?

Gắn **RQ1 với S1**, **RQ2 với S2–S3** và **RQ3 với S4**. Giới hạn kết luận trong mạng IP có dây với các nhánh độc lập và 120 luồng UDP cùng tốc độ. Nhóm đo hiệu năng truyền dữ liệu. Thời gian chạy thuật toán và thời gian hội tụ giao thức nằm ngoài phạm vi.

**Cần học** · Phân biệt tải ứng dụng, dung lượng nút thắt và thông lượng IP nhận được. Tập vẽ lại mạng 8 nút rồi chỉ vị trí R1–R2 bị ngắt trong S4. Đọc [đề cương, mục 1.1–1.3 và 3.2](REPORT_OUTLINE.md).

**Tự luyện phản biện** · Vì sao các đường cùng chi phí nhưng khác dung lượng? Nhóm quy định mỗi liên kết có chi phí 1. Ba đường cùng có ba liên kết nên cùng chi phí 3. Tốc độ truyền được đặt riêng cho từng nhánh.

**Chuyển lời** · “Trước khi so sánh hiệu năng, chúng ta cần biết mạng tìm được những tuyến nào và chọn tuyến cho mỗi luồng ra sao.”

## II. TV2 · Tìm đường ngắn nhất và chọn tuyến theo luồng

**Nhiệm vụ** · Tự tính được đường đi của một luồng và tỷ lệ phân tải kỳ vọng. Phần này khó nhì vì phải giải thích được cả quy tắc chọn đường lẫn cách băm luồng. Chỉ dùng ví dụ lý thuyết trên slide 3–5.

### Slide 3 · Từ tập đường ngắn nhất đến tuyến của từng luồng

1. **Tìm đường.** Cả ba cấu hình đều dùng Dijkstra từ đích D để tính khoảng cách ngắn nhất và xác định các nhánh đủ điều kiện tại S. Ban đầu, P1, P2 và P3 cùng có chi phí 3.
2. **Chọn tuyến.** Cấu hình đơn đường lấy tuyến có ID nhỏ nhất là P1 cho mọi luồng. Đây là quy tắc phá hòa của nhóm. ECMP và WCMP giữ cả ba tuyến để chọn riêng cho từng luồng. Nguồn quyết định nhánh đi, các bộ định tuyến trung gian chuyển tiếp theo tuyến tĩnh.
3. **Đọc nhãn trong bảng.** Cột `Dijkstra` chỉ đối chứng đơn đường. Điểm khác biệt giữa ba cấu hình nằm ở cách chọn tuyến sau khi tìm được tập đường ngắn nhất.

### Slide 4 · ECMP và WCMP gán một luồng vào đường nào?

Vẽ hai thanh từ 0 đến dưới 1. Nguồn băm năm trường gồm IP nguồn, IP đích, cổng nguồn, cổng đích và giao thức. Khi tập đường và seed giữ nguyên, các gói cùng luồng đi cùng đường.

- **ECMP** chia đều miền băm cho ba đường. Đặt vạch chia tại 1/3 và 2/3.
- **WCMP** dùng trọng số bằng dung lượng nút thắt từng đường chia tổng dung lượng. Với 10/20/30 Mbps, tỷ lệ là 1:2:3. Đặt vạch chia tại 1/6 và 1/2.
- Đánh dấu **0,25** trên cả hai thanh. Cùng giá trị băm này, ECMP chọn P1 còn WCMP chọn P2. Trọng số WCMP trong bài là tĩnh. Khi nguồn nhận thông báo lỗi, hai phương pháp chia lại miền băm trên các đường còn hoạt động và giữ nguyên seed.

### Slide 5 · Tính tay với tải ứng dụng 45 Mbps

| Phân phối lý thuyết, bỏ qua tiêu đề và sai lệch băm | P1 · 10 Mbps | P2 · 20 Mbps | P3 · 30 Mbps |
|---|---:|---:|---:|
| Tải của đối chứng đơn đường | 45 Mbps | 0 Mbps | 0 Mbps |
| Tải kỳ vọng ECMP | 15 Mbps | 15 Mbps | 15 Mbps |
| Tải kỳ vọng WCMP | 7,5 Mbps | 15 Mbps | 22,5 Mbps |
| Tải chia dung lượng với ECMP | 150% | 75% | 50% |
| Tải chia dung lượng với WCMP | 75% | 75% | 75% |

Mức 150% biểu thị tải được giao cho P1 so với dung lượng của nó. Nếu tình trạng này kéo dài, hàng đợi có thể đầy, gói phải chờ lâu hơn hoặc bị loại. Từ đó dự đoán ECMP có thể có trễ cao hơn và PDR thấp hơn WCMP ở cấu hình này. TV4 sẽ đối chiếu dự đoán với số đo.

**Tập giải thích khi có lỗi** · S4 dùng mạng 10/10/30 Mbps. Khi S nhận thông báo mất P1, đối chứng chọn P2. Trên P2 và P3, ECMP chia miền băm theo tỷ lệ 1:1, WCMP theo tỷ lệ 1:3. Đây là quy tắc chọn tuyến. TV3 sẽ giải thích cách xác định thời điểm thông lượng phục hồi.

**Cần học** · Đọc [đề cương, mục 2.1–2.7](REPORT_OUTLINE.md) và [quy tắc chọn đường ở mục 3](PROJECT_CONTEXT.md). Có thể tra `Shortest`, `Configure` và `RouteOutput` trong [mã định tuyến](scratch/multipath/routing.h) để phân biệt tìm đường, gán luồng và chuyển gói. Tập vẽ hai thanh và tính bằng tay.

**Tự luyện phản biện** · Với 120 luồng, ECMP có chắc chia đúng 40 luồng mỗi đường? Mỗi đường chiếm một phần ba miền băm. Số giá trị băm thực tế rơi vào từng khoảng có thể lệch khỏi 40.

**Chuyển lời** · “Đó là tỷ lệ kỳ vọng. Nhóm đã thiết kế mô phỏng thế nào để biết tải thực sự đi đâu và bao nhiêu gói đến đích?”

## III. TV3 · Thiết kế thí nghiệm và cách đo hiệu năng

**Nhiệm vụ** · Giải thích cách so sánh công bằng, đại lượng nào được đo ở đâu và quy tắc xác nhận phục hồi. Dùng sơ đồ của TV1 làm điểm tham chiếu.

### Slide 6 · Nhóm giữ những gì giống nhau giữa ba cấu hình?

ns-3.45 mô phỏng mạng bằng C++. Python tổng hợp số liệu và vẽ biểu đồ. Chia tổng tải cho 120 luồng UDP cùng tốc độ. Mỗi gói mang 1.024 byte dữ liệu ứng dụng. Mặc định mỗi liên kết trễ 5 ms, hàng đợi DropTail chứa 100 gói. Mô phỏng 100 giây, phát từ giây 1 đến trước giây 98, dành 2 giây cuối để nhận gói đang truyền.

Mỗi điều kiện có 1 lượt đơn đường tất định và 20 cặp ECMP/WCMP. Trong từng cặp, hai phương pháp dùng cùng luồng, cùng hàm băm và cùng seed. Đổi seed giữa các cặp để quan sát biến thiên. Tính chỉ số theo từng lượt rồi mới lấy trung bình. Đơn vị lặp là lượt mô phỏng.

### Slide 7 · Bốn kịch bản kiểm tra điều gì?

| Kịch bản | Điều kiện khảo sát | Số cấu hình |
|---|---|---:|
| S1 | Tăng tải 5–70 Mbps, bước 5 Mbps, giữ ba đường 10/20/30 Mbps | 14 |
| S2 | Đổi số đường từ 2 đến 5 và dung lượng từng nhánh, giữ tổng 60 Mbps và tải 45 Mbps | 4 |
| S3 | Giữ tải 45 Mbps, đổi độ chênh dung lượng từ H0 đến H4. H2-delay thử riêng ảnh hưởng của trễ | 6 |
| S4 | Ba đường 10/10/30 Mbps, ngắt R1–R2 lúc 50 s, báo cho nguồn lúc 50,1 s. Thử tải 8, 15, 30, 45 Mbps | 4 |

Tổng cộng 28 × 41 = 1.148 lượt. Mạng cơ sở có 8 nút. Riêng S2 có 2 + 2k nút với k đường.

**Lưu ý khi phân tích** · S1 ở 45 Mbps, S2 với ba đường và S3-H2 có cùng điều kiện thí nghiệm. Vẫn dùng kết quả trong từng kịch bản để trả lời câu hỏi tương ứng và kiểm tra chéo theo cùng seed. Khi tổng hợp, không tính ba cấu hình này thành ba mẫu độc lập.

### Slide 8 · Tám chỉ số được đo ở đâu?

| Câu hỏi | Chỉ số và cách hiểu |
|---|---|
| Đích nhận được gì? | FlowMonitor đo **Throughput** là thông lượng IP nhận được (Mbps), **Delay** là độ trễ trung bình (ms), **PDR** là tỷ lệ gói đến đích (%) và **Jitter** là biến thiên độ trễ giữa các gói liên tiếp trong cùng luồng (ms). |
| Vì sao hiệu năng khác nhau? | **PTD** là phần trăm byte IP được giao cho từng đường tại nguồn trước hàng đợi. **JFI** càng gần 1 thì tải chia cho dung lượng càng đồng đều. **MLU** là tỷ lệ thời gian bận của chiều liên kết bận nhất. |
| Khi nào phục hồi? | **RT** tính bằng ms từ lúc lỗi đến đầu chuỗi ba khoảng 100 ms liên tiếp, mỗi khoảng đạt ít nhất 90% thông lượng trung bình của chính lượt đó trong 10 giây trước lỗi. |

**Hình cần chuẩn bị** · Vẽ trục thời gian S4 gồm trước lỗi, chờ thông báo từ 50 đến 50,1 giây và sau cập nhật. Đánh dấu mốc tham chiếu từ giây 40 đến trước giây 50. Nếu khoảng đầu chưa đạt và ba khoảng tiếp theo đều đạt, đến 50,4 giây mới xác nhận chuỗi bắt đầu lúc 50,1 giây. RT trong ví dụ này bằng 100 ms.

**Cần học để phản biện** · Xem [mục 5–7 và 9](PROJECT_CONTEXT.md) và [bảng độ phủ](analysis/main/coverage.csv). Thông lượng toàn lượt dùng tổng byte IP nhận kể cả trong 2 giây chờ, nhân 8 rồi chia cho 97 giây và một triệu để đổi ra Mbps. PDR theo pha dựa trên lúc gửi gói, còn thông lượng theo thời gian dựa trên lúc nhận. RT trung bình chỉ tính các lượt phục hồi sau gián đoạn. Nếu ba khoảng đầu cùng đạt thì ghi không gián đoạn và RT bằng 0. Nếu hết thời gian hoặc thiếu mốc thì ghi N/A.

**Tự luyện phản biện** · Vì sao cần bộ đếm riêng ngoài FlowMonitor? FlowMonitor cho biết gói nào đến đích. Muốn biết nhánh nào được giao bao nhiêu byte trước khi mất gói, nhóm phải đếm tại nguồn. Mức bận của từng liên kết cũng cần được theo dõi riêng.

**Chuyển lời** · “Từ bốn kịch bản và các phép đo này, nhóm thu được những kết quả nào?”

## IV. TV4 · Kết quả S1–S4, thảo luận và kết luận

**Nhiệm vụ** · Dùng một hình hoặc bảng cho từng kịch bản, giải thích một phát hiện chính và chốt ba câu hỏi mở đầu. Đây là phần khó nhất vì cần giải thích cả những trường hợp các chỉ số cho thứ tự khác nhau. Ưu tiên thời gian cho S3 và S4.

Các số đo ECMP và WCMP là trung bình 20 lượt mỗi phương pháp, riêng RT chỉ lấy các lượt phục hồi sau gián đoạn. Đối chứng đơn đường có một lượt tất định. Tra [bảng so sánh](analysis/main/compare.csv), [phân tải từng đường](analysis/main/distribution.csv) và [chỉ số theo pha](analysis/main/phase_metrics.csv). Các đoạn **Khi được hỏi** dành để luyện phản biện.

### Slide 9 · S1 (RQ1) — Tăng tải ảnh hưởng thế nào đến hiệu năng? · 60 giây

Dùng [biểu đồ thông lượng S1](figures/main/flows-120/S1_throughput_mbps.png). Ở tải 5 Mbps, cả ba cấu hình đều đạt khoảng 5,14 Mbps ở lớp IP. Từ tải 10 Mbps, đối chứng đơn đường đạt khoảng 9,99 Mbps và gần như đi ngang. ECMP và WCMP tiếp tục tăng đến mức tải cao nhất đã thử.

| Ở tải 70 Mbps | Đơn đường | ECMP | WCMP |
|---|---:|---:|---:|
| Thông lượng IP (Mbps) | 9,99 | 53,63 | 59,57 |
| Độ trễ (ms) | 101,75 | 45,40 | 53,52 |
| PDR (%) | 13,89 | 74,58 | 82,84 |
| Jitter (ms) | 0,087 | 0,101 | 0,111 |

**Điểm cần nói** · Ở 70 Mbps, WCMP giao được nhiều dữ liệu hơn ECMP nhưng trễ và jitter cũng cao hơn. Trong các mức đã thử, lần đầu quan sát thấy mất gói ở 10 Mbps với đơn đường (1/1 lượt), 25 Mbps với ECMP (3/20) và 40 Mbps với WCMP (1/20). Bước tải 5 Mbps giới hạn độ chính xác của các mốc này. Tra [kết quả từng lượt](analysis/main/runs.csv).

### Slide 10 · S2 (RQ2) — Đổi cấu hình đường đi ảnh hưởng đến tỷ lệ giao gói ra sao? · 45 giây

Dùng [biểu đồ PDR của S2](figures/main/flows-120/S2_pdr_pct.png). WCMP đạt PDR cao hơn ECMP ở cả bốn cấu hình. Tại tải 45 Mbps với hai đường 15/45 Mbps, PDR đạt 32,40% với đơn đường, 82,24% với ECMP và 99,74% với WCMP. Nhánh nhỏ chiếm 25% dung lượng nhưng nhận toàn bộ tải với đơn đường, 50,17% với ECMP và 25,58% với WCMP. Số đường và dung lượng từng nhánh cùng thay đổi nên chưa tách được ảnh hưởng riêng của số đường.

### Slide 11 · S3 (RQ2) — Dự đoán ở slide 5 có đúng với số đo? · 80 giây

Ở H0 với ba đường 20 Mbps, ECMP và WCMP cùng đạt 46,23 Mbps và trễ 17,46 ms. Nhóm đã đối chiếu 2.400 ánh xạ luồng và xác nhận hai phương pháp chọn đường giống nhau [ở mục 11](PROJECT_CONTEXT.md). Đến H2, trở lại ví dụ mở đầu.

| H2, tải 45 Mbps, ba đường 10/20/30 Mbps | Đơn đường | ECMP | WCMP |
|---|---:|---:|---:|
| Thông lượng IP (Mbps) | 9,99 | 40,54 ± 1,06 | 46,09 ± 0,20 |
| Độ trễ trung bình (ms) | 101,71 | 37,22 ± 0,56 | 19,25 ± 3,02 |
| PDR (%) | 21,61 | 87,69 ± 2,30 | 99,70 ± 0,43 |
| Jitter (ms) | 0,136 | 0,040 ± 0,001 | 0,006 ± 0,007 |

Dấu ± ghi nửa độ rộng khoảng tin cậy 95% cho trung bình từng phương pháp qua 20 lượt, lấy từ [bảng chỉ số](analysis/main/metrics.csv). Đơn đường có một giá trị đo.

Ở H2, cả hai phương pháp đa đường đều đạt thông lượng và PDR cao hơn, trễ và jitter thấp hơn đối chứng chọn P1. P1 chiếm 16,67% dung lượng, nhận 33,92% số byte với ECMP và 16,96% với WCMP. JFI lần lượt là 0,8123 và 0,9762, MLU xấp xỉ 100% và 89,88%. Các số đo này giúp giải thích vì sao WCMP giảm được trễ và mất gói trong ví dụ H2.

**Khi được hỏi** · Dùng [bảng PTD ba đường](README.md#3-xem-kết-quả) để phân biệt tỷ trọng dung lượng và tỷ trọng byte thực đo. H2-delay là phép thử riêng. Khi trễ mỗi liên kết trên P1/P2/P3 lần lượt là 5/10/15 ms, trễ đầu cuối của ECMP tăng lên 54,16 ms và WCMP lên 39,23 ms. Thông lượng và jitter của từng phương pháp giữ nguyên so với H2.

### Slide 12 · S4 (RQ3) — Sau khi đổi tuyến, thông lượng phục hồi đến đâu? · 105 giây

Mở bằng [đồ thị quanh sự cố ở tải 45 Mbps](figures/main/flows-120/S4-45Mbps_throughput_mbps_zoom.png). Trong riêng khoảng từ 51,0 đến trước 51,1 giây, thông lượng tại đích đạt 10,02 Mbps với đơn đường, 32,99 Mbps với ECMP và 39,74 Mbps với WCMP. Đây là [số đo của một khoảng 100 ms](analysis/main/timeline.csv). Đặt cạnh đồ thị bảng sau.

| S4, tải 45 Mbps | Đơn đường | ECMP | WCMP |
|---|---:|---:|---:|
| Thông lượng tham chiếu trước lỗi (Mbps) | 9,98 | 35,24 | 45,30 |
| PDR sau cập nhật | 21,63% | 71,42% | 86,01% |
| Lượt phục hồi sau gián đoạn | 1/1 | 17/20 | 4/20 |
| Lượt hết thời gian chờ | 0 | 3 | 16 |
| RT trung bình của các lượt phục hồi (ms) | 200 | 164,71 | 200 |

Trong 100 ms chờ thông báo, nguồn vẫn dùng ánh xạ cũ. Sau cập nhật, cả ba cấu hình đều ngừng giao tải mới cho P1. Đơn đường chuyển sang P2. Trên P2/P3, ECMP chia khoảng 50%/50%, WCMP chia khoảng 26%/74%. Hai đường còn lại có dung lượng 10 và 30 Mbps.

**Điểm cần nói** · Đơn đường đạt lại mốc thấp dù PDR sau cập nhật chỉ đạt 21,63%. Lấy 90% thông lượng tham chiếu trung bình của ECMP và WCMP để minh họa, ta được khoảng 31,72 và 40,77 Mbps. Sau lỗi chỉ còn 40 Mbps dung lượng danh định. WCMP khó đạt lại mốc cao của chính mình dù vẫn giao được tỷ lệ gói lớn hơn. Nhóm xác định RT từ mốc và chuỗi thông lượng riêng của từng lượt.

**Khi được hỏi** · Ở tải 45 Mbps, PDR trước lỗi, lúc chờ và sau cập nhật lần lượt là 76,25% → 54,59% → 71,42% với ECMP và 98,00% → 78,52% → 86,01% với WCMP. Ở tải 30 Mbps, ECMP phục hồi 4/20 lượt, WCMP 20/20. Ở 8 và 15 Mbps, cả hai phục hồi 20/20 lượt.

### Slide 13 · Kết luận và giới hạn · 40 giây

1. **RQ1 · Tăng tải.** Hai cấu hình đa đường bắt đầu có mất gói ở mức tải cao hơn đối chứng chọn P1. Ở 70 Mbps, WCMP đạt thông lượng cao hơn ECMP nhưng trễ và jitter cũng cao hơn.
2. **RQ2 · Đổi cấu hình đường.** Ở H0, ECMP và WCMP cho cùng kết quả. Ở H2, WCMP giảm tải cho P1, đưa PDR lên 99,70% so với 87,69% của ECMP và 21,61% của đơn đường.
3. **RQ3 · Sự cố.** Cả ba đều chuyển khỏi P1. Ở 45 Mbps, WCMP giao được tỷ lệ gói cao hơn ECMP dù ít lượt đạt lại ngưỡng riêng hơn. Độ trễ thông báo cố định 100 ms không cho phép suy ra thời gian hội tụ giao thức.

**Cần học** · Đọc [đề cương, phần IV–V](REPORT_OUTLINE.md) và [ghi chú phân tích ở mục 11](PROJECT_CONTEXT.md). Tập nói mỗi kết quả theo thứ tự điều kiện đo, con số, nguyên nhân và giới hạn.

**Tự luyện phản biện** · Vì sao tải 45 Mbps mà WCMP đạt 46,09 Mbps ở H2? Tải đặt tại ứng dụng chỉ tính dữ liệu bên trong gói UDP. Thông lượng IP đo ở đích còn tính tiêu đề IP và UDP.

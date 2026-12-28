# Đề cương báo cáo đồ án môn Truyền thông dữ liệu

**Đánh giá hiệu năng định tuyến đa đường với ECMP và WCMP trong mạng IP có dây bằng mô phỏng ns-3**

**English report title** · Performance Evaluation of ECMP and WCMP Multipath Routing in Wired IP Networks Using ns-3

Đề cương dùng tiếng Việt để nhóm trao đổi. Bản nộp viết bằng tiếng Anh, gồm Abstract, I. Introduction, II. Background and Routing Methods, III. Simulation Setup, IV. Results and Discussion, V. Conclusion và References. Dùng tiếng Anh cho cả bảng, hình và chú thích.

## TÓM TẮT

Viết sau cùng. Trong một đoạn, nêu bài toán đánh giá hiệu năng định tuyến đa đường, hai phương pháp ECMP và WCMP, đối chứng đơn đường và điều kiện mô phỏng. Chọn kết quả đầu cuối tiêu biểu và một nhận xét về phục hồi sau lỗi. Gắn mỗi số đo với điều kiện đo và giới hạn kết luận.

## I. GIỚI THIỆU

### 1.1. Bối cảnh và lý do chọn đề tài

Khi có nhiều đường ngắn nhất từ nguồn đến đích, mạng có thể chọn một đường cho mọi luồng hoặc chọn riêng cho từng luồng. Đặt vấn đề liệu định tuyến đa đường có giúp đích nhận được nhiều dữ liệu hơn, giảm trễ và giảm mất gói ở các mức tải khác nhau. Dùng ví dụ các đường cùng chi phí nhưng khác dung lượng để giải thích vì sao hiệu quả còn phụ thuộc vào cách chọn tuyến. Nêu thêm trường hợp một liên kết ngừng hoạt động.

### 1.2. Vấn đề và câu hỏi nghiên cứu

**Câu hỏi nghiên cứu**

> Trong mạng IP có dây, việc chọn định tuyến đơn đường, ECMP hay WCMP ảnh hưởng thế nào đến hiệu năng đầu cuối khi tải hoặc cấu hình đường đi thay đổi và đến khả năng phục hồi thông lượng sau sự cố liên kết?

### 1.3. Mục tiêu và phạm vi

So sánh ECMP và WCMP theo luồng trên các nhánh độc lập, với 120 luồng UDP cùng tốc độ. WCMP dùng trọng số tĩnh theo dung lượng. Dijkstra đơn đường làm đối chứng. Triển khai câu hỏi chính thành ba câu hỏi con.

| Câu hỏi | Kịch bản | Bằng chứng chính |
|---|---|---|
| **RQ1** · Khi tải tăng, thông lượng IP, độ trễ, PDR và jitter của ECMP và WCMP thay đổi thế nào so với định tuyến đơn đường? | S1 | Bốn chỉ số đầu cuối theo tải và mức tải đầu tiên quan sát thấy mất gói |
| **RQ2** · Khi cấu hình đường đi thay đổi, hiệu năng của ECMP và WCMP khác nhau ra sao và cách chọn tuyến theo luồng giải thích được gì? | S2, S3 | Bốn chỉ số đầu cuối theo cấu hình, đối chiếu với PTD, JFI và MLU |
| **RQ3** · Sau sự cố liên kết, mỗi phương pháp chuyển tuyến và phục hồi thông lượng như thế nào? | S4 | Thông lượng theo thời gian, PDR theo pha, RT và số lượt theo trạng thái, đối chiếu với tuyến được chọn |

## II. CƠ SỞ LÝ THUYẾT VÀ PHƯƠNG PHÁP NGHIÊN CỨU

Lồng ghép nghiên cứu liên quan vào từng mục. Với mỗi nguồn chính, nêu cơ chế đã công bố, giả định của công trình và cách nhóm áp dụng trong mô hình này. Dẫn nguồn ngay tại nhận định được hỗ trợ.

- **2.1. Định tuyến đơn đường và đa đường.** Giải thích việc tìm tuyến từ nguồn đến đích và cách chuyển tiếp các gói cùng luồng. Liên hệ việc chọn tuyến với thông lượng, trễ hàng đợi và mất gói.
- **2.2. Tìm tập đường ngắn nhất.** Cả ba cấu hình dùng Dijkstra từ đích để tính khoảng cách và xác định các nhánh đủ điều kiện tại nguồn. Mỗi liên kết hoạt động có chi phí 1.
- **2.3. Đối chứng đơn đường.** Cấu hình mang nhãn Dijkstra trong bảng kết quả chọn một đường cho mọi luồng. Khi nhiều đường cùng chi phí, nhóm chọn ID nhỏ nhất.
- **2.4. Định tuyến đa đường đồng chi phí (ECMP).** Mỗi đường trong tập $k$ đường đủ điều kiện nhận $1/k$ miền băm.
- **2.5. Định tuyến đa đường có trọng số (WCMP).** Nhóm chọn trọng số $C_i/\sum_j C_j$ trên tập đường đủ điều kiện. Trọng số không tự điều chỉnh theo mức nghẽn.
- **2.6. Phân phối lưu lượng theo luồng.** Mô tả cách băm bộ năm trường của luồng tại nguồn và chọn khoảng trọng số tích lũy. Giải thích vì sao tỷ trọng byte thực đo có thể lệch khỏi tỷ trọng miền băm với 120 luồng. Dùng tỷ số giữa tải phân vào từng đường và dung lượng của đường đó để nhận diện nguy cơ nghẽn.
- **2.7. Phân phối lại lưu lượng khi liên kết gặp sự cố.** Khi nhận thông báo, nguồn tính lại tập đường và chia lại miền băm, giữ nguyên seed. Phân biệt thời điểm cập nhật tuyến với thời điểm thông lượng đạt ngưỡng phục hồi.

## III. THIẾT LẬP MÔ PHỎNG

### 3.1. Môi trường mô phỏng

Nêu vai trò của ns-3.45, FlowMonitor, bộ đếm tại nguồn, liên kết và đích, cùng cách tổng hợp dữ liệu bằng Python.

### 3.2. Sơ đồ mạng

Mô hình cơ sở có 8 nút, 3 đường từ S đến D, mỗi đường gồm 3 liên kết điểm nối điểm riêng. Với $k$ đường ở S2, mạng có $2+2k$ nút.

### 3.3. Tham số mô phỏng

- Lập bảng tham số chung theo [thiết kế thí nghiệm](PROJECT_CONTEXT.md), mục 5 và 7. Nêu tổng tốc độ phát dữ liệu ứng dụng, kích thước dữ liệu ứng dụng trong mỗi gói UDP 1.024 byte, hàng đợi DropTail 100 gói, trễ mặc định 5 ms mỗi liên kết, thời gian phát từ giây 1 đến trước giây 98 và 2 giây chờ cuối.
- Kế hoạch gồm 28 cấu hình và 1.148 lượt. Mỗi cấu hình có 1 lượt Dijkstra tất định và 20 cặp ECMP/WCMP dùng cùng seed trong mỗi cặp. Giữ nguyên lưu lượng, cấu trúc mạng và cửa sổ đo trong từng phép so sánh.
- Tính chỉ số từng lượt rồi trình bày trung bình, số lượt hợp lệ và khoảng tin cậy 95% theo phân phối t Student cho từng phương pháp khi có đủ mẫu. Nêu rõ nguồn biến thiên là seed của hàm băm. Dijkstra chỉ có một giá trị. Xử lý riêng các trạng thái phục hồi ở S4.

### 3.4. Chỉ số đánh giá

Trình bày công thức, đơn vị, điểm đo và cửa sổ đo của tám chỉ số theo mục 6 và 9 của thiết kế. Ghi N/A khi mẫu số bằng 0.

- **3.4.1. Hiệu năng đầu cuối.** Thông lượng IP toàn lượt bằng $8B_{rx}/(97\times 10^6)$ Mbps, với $B_{rx}$ là tổng số byte IP nhận được kể cả trong 2 giây chờ. Nêu cách tính độ trễ, PDR và jitter từ bộ đếm luồng. PDR từng pha phân nhóm gói theo thời điểm phát.
- **3.4.2. Phân bố lưu lượng và sử dụng liên kết.** PTD dùng byte IP phân tại S trước hàng đợi. JFI dùng $x_i=B_i/C_i$ với $B_i$ là số byte phân cho nhánh $i$ trong cùng khoảng đo. MLU là tỷ lệ thời gian bận cao nhất trong các chiều liên kết.
- **3.4.3. Phục hồi lưu lượng.** Mỗi lượt S4 dùng thông lượng IP trung bình trong $[40,50)$ giây làm mốc riêng. Từ giây 50, tìm ba khoảng 100 ms liên tiếp đầu tiên mà từng khoảng đạt ít nhất 90% mốc. RT tính từ lúc lỗi đến đầu chuỗi đạt ngưỡng. Nêu cách xử lý lượt không gián đoạn, chưa phục hồi hoặc thiếu mốc.

### 3.5. Kịch bản mô phỏng

| Mục | Điều kiện khảo sát | Số cấu hình |
|---|---|---:|
| 3.5.1. Thay đổi tải lưu lượng (S1) | Tải 5–70 Mbps, bước 5 Mbps, ba nhánh 10/20/30 Mbps | 14 |
| 3.5.2. Thay đổi cấu hình đường đi (S2) | 2–5 nhánh, tải 45 Mbps, tổng dung lượng 60 Mbps, tỷ số lớn nhất/nhỏ nhất bằng 3 | 4 |
| 3.5.3. Thay đổi mức chênh lệch dung lượng (S3) | H0–H4 trên ba nhánh, tổng dung lượng 60 Mbps, tải 45 Mbps. H2-delay thay đổi trễ từng liên kết theo nhánh thành 5/10/15 ms | 6 |
| 3.5.4. Chuyển tuyến và phục hồi thông lượng sau sự cố liên kết (S4) | Tải 8, 15, 30, 45 Mbps trên ba nhánh 10/10/30 Mbps. Ngắt hai chiều R1–R2 của P1 lúc 50 s đến cuối lượt, thông báo tới S lúc 50,1 s | 4 |

Ghi đầy đủ dung lượng từng nhánh ở S2 và S3 theo mục 7 của thiết kế.

**Ba hình minh họa dự kiến**

Ghi rõ các tỷ lệ lý thuyết trong hình để phân biệt với số liệu thực nghiệm ở phần IV.

1. **Sơ đồ mạng** — tám nút, ba đường độc lập từ S đến D.
2. **Phân phối lưu lượng của ECMP và WCMP** — tỷ lệ miền băm trên ba nhánh 10/20/30 Mbps.
3. **Sự cố liên kết và phân phối lại lưu lượng** — ba giai đoạn trước lỗi, chờ thông báo và sau khi cập nhật đường đi.

## IV. KẾT QUẢ VÀ THẢO LUẬN

### 4.1. Hiệu năng đầu cuối khi tăng tải (S1, RQ1)

So sánh ba cấu hình định tuyến ở cùng tải. Xem xét thông lượng IP, độ trễ, PDR và jitter từ tải thấp đến khi nghẽn. Nêu rõ trường hợp thông lượng tăng đi kèm độ trễ cao hơn nếu quan sát được.

Với mỗi phương pháp, tìm mức tải nhỏ nhất đã thử có ít nhất một lượt mất gói. Ghi số lượt mất gói trên tổng số lượt tại mức đó. Nêu thông lượng IP trung bình cao nhất trong các mức đã đo và tải UDP tương ứng. Đọc MLU cùng PDR, độ trễ và jitter để nhận diện dấu hiệu nghẽn. Bước tải 5 Mbps giới hạn độ chính xác khi xác định điểm bắt đầu nghẽn.

### 4.2. Ảnh hưởng của cấu hình đường đi đến hiệu năng (S2, RQ2)

Trong từng cấu hình, so sánh bốn chỉ số đầu cuối của ECMP, WCMP và đối chứng đơn đường. Dùng PTD, JFI và MLU để giải thích những chênh lệch đáng chú ý. Sau đó đối chiếu các cấu hình 2–5 đường. Số đường và dung lượng từng nhánh cùng thay đổi nên chưa thể tách riêng tác động của số đường.

### 4.3. Hiệu năng khi các đường có dung lượng khác nhau (S3, RQ2)

Ở H0, so sánh hiệu năng khi các đường bằng dung lượng và dùng kết quả kiểm tra ánh xạ luồng ở mục 11 của tài liệu dự án để giải thích. Với H1–H4, trình bày thông lượng, độ trễ, PDR và jitter của ba cấu hình định tuyến. Dùng H2 làm ví dụ chính. Sau đó đối chiếu PTD với tỷ trọng dung lượng, xem xét JFI và MLU để giải thích chênh lệch hiệu năng. Chỉ ra trường hợp các chỉ số cho thứ tự khác nhau nếu có.

Với H2, vẽ ba nhóm cột P1, P2, P3. Mỗi nhóm đặt tỷ trọng dung lượng lý tưởng (lần lượt 16,67%, 33,33%, 50,00%) cạnh PTD thực đo của ECMP và WCMP. Nếu dùng biểu đồ mặc định thiếu mốc lý tưởng, bổ sung bảng đối chiếu ở mục 3 của README. So sánh riêng H2-delay với H2 về thông lượng, độ trễ và jitter.

### 4.4. Chuyển tuyến và phục hồi thông lượng sau sự cố liên kết (S4, RQ3)

Theo dõi thông lượng tại đích quanh thời điểm lỗi. So sánh PDR trong ba pha trước lỗi, chờ thông báo 100 ms và sau cập nhật. Đọc PTD, JFI và MLU cùng pha để giải thích kết quả. Kiểm tra nguồn ngừng gán lưu lượng cho P1 sau thông báo và đối chiếu tỷ trọng trên P2, P3 với dung lượng còn lại 10 và 30 Mbps.

Ở từng mức tải, đặt mốc trước lỗi và số lượt theo từng trạng thái cạnh RT trung bình của những lượt phục hồi sau gián đoạn. Đối chiếu với thông lượng tuyệt đối theo thời gian và PDR sau cập nhật. Giải thích vì sao hai phương pháp có thể khác thứ tự khi xét tỷ lệ đạt ngưỡng riêng và hiệu năng thực tế sau lỗi.

### 4.5. So sánh tổng hợp và giới hạn nghiên cứu

Tổng hợp theo RQ1–RQ3. Với mỗi câu hỏi, chọn kết quả định lượng tiêu biểu, chỉ rõ điều kiện, cơ chế giải thích và giới hạn của nhận xét. Nêu khi nào đa đường có lợi so với đối chứng và khi nào ECMP và WCMP cho kết quả gần nhau. Phân biệt thông lượng cao với độ trễ thấp, thời điểm đổi tuyến với thời điểm phục hồi thông lượng.

Thảo luận ảnh hưởng của quy tắc phá hòa theo ID nhỏ nhất, thường đưa Dijkstra lên nhánh dung lượng thấp nhất. Giới hạn kết luận ở các nhánh độc lập, 120 luồng UDP cùng tốc độ, trọng số tĩnh và sự cố đã mô phỏng. Thông báo lỗi cố định 100 ms không cho phép suy ra thời gian hội tụ giao thức.

## V. KẾT LUẬN

Trả lời lần lượt RQ1–RQ3 bằng các phát hiện đã chứng minh ở phần IV, rồi kết luận về điều kiện mà mỗi phương pháp có lợi thế hoặc cho kết quả gần nhau. Giữ nguyên giới hạn đã nêu ở mục 4.5. Không đưa số liệu hay phân tích mới vào kết luận.

## TÀI LIỆU THAM KHẢO

Liệt kê theo chuẩn IEEE, đánh số theo thứ tự xuất hiện. Mỗi mục phải có trích dẫn trong bài và mỗi trích dẫn phải dẫn tới nguồn đã kiểm chứng.

---

## Gợi ý phân bổ cho báo cáo khoảng 20–25 trang

| Phần | Nội dung chính | Số trang dự kiến |
|---|---|---:|
| Tóm tắt | Tóm tắt đồ án | 0,5 |
| I. Giới thiệu | Lý do chọn đề tài, vấn đề, mục tiêu và phạm vi | 1–2 |
| II. Cơ sở lý thuyết và phương pháp nghiên cứu | Nguyên lý, công thức và sơ đồ phân luồng | 4–5 |
| III. Thiết lập mô phỏng | ns-3, sơ đồ mạng, tham số, 8 tiêu chí và 4 kịch bản | 4–5 |
| IV. Kết quả và thảo luận | Hiệu năng theo tải, cấu hình đường đi và khả năng phục hồi sau lỗi | 8–10 |
| V. Kết luận | Kết luận từ kết quả mô phỏng | 1 |
| Tài liệu tham khảo | Tài liệu tham khảo | 1 |

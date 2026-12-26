# Đề cương báo cáo đồ án môn Truyền thông dữ liệu

**Đánh giá khả năng cân bằng tải của ECMP và WCMP trong mạng IP có dây bằng mô phỏng ns-3**

## TÓM TẮT

Viết sau cùng. Trong một đoạn, nêu vấn đề, thiết kế so sánh và các phát hiện chính đã kiểm chứng. Gắn mỗi con số tiêu biểu với điều kiện đo. Kết thúc bằng phạm vi áp dụng của kết luận.

## I. GIỚI THIỆU

### 1.1. Bối cảnh và lý do chọn đề tài

Giải thích vì sao hai đường có cùng số chặng có thể phục vụ lưu lượng ở tốc độ khác nhau. Từ đó đặt vấn đề khi nào chia đều miền băm có thể khiến một nhánh nghẽn trong lúc nhánh khác còn dư dung lượng.

### 1.2. Vấn đề và câu hỏi nghiên cứu

**Câu hỏi nghiên cứu**

> Trong mạng IP có dây với các đường đi cùng chi phí nhưng khác dung lượng, ECMP và WCMP khác nhau thế nào về khả năng cân bằng tải, hiệu năng truyền tải và cách phân phối lại lưu lượng khi một liên kết gặp sự cố?

### 1.3. Mục tiêu và phạm vi

So sánh ECMP và WCMP theo luồng trên các nhánh độc lập, với 120 luồng UDP cùng tốc độ. WCMP dùng trọng số tĩnh theo dung lượng. Dijkstra đơn đường làm đối chứng. Triển khai câu hỏi chính thành ba câu hỏi con.

| Câu hỏi | Kịch bản | Bằng chứng chính |
|---|---|---|
| **RQ1.** Tải được phân cho mỗi đường tương xứng với dung lượng đến mức nào? | S3 là trọng tâm, S2 bổ trợ | PTD so với tỷ trọng dung lượng, JFI chuẩn hóa và MLU |
| **RQ2.** Khi tải hoặc cấu hình đường đi thay đổi, khác biệt về phân tải ảnh hưởng thế nào đến hiệu năng đầu cuối? | S1, S2, S3 | Thông lượng IP, độ trễ, PDR và jitter đối chiếu với mức phân tải |
| **RQ3.** Sau sự cố, hai phương pháp phân phối lại tải và phục hồi thông lượng như thế nào? | S4 | PTD, JFI, MLU và PDR theo pha, thông lượng theo thời gian, RT và số lượt theo trạng thái |

## II. CƠ SỞ LÝ THUYẾT VÀ PHƯƠNG PHÁP NGHIÊN CỨU

Lồng ghép nghiên cứu liên quan vào từng mục. Với mỗi nguồn chính, nêu cơ chế đã công bố, giả định của công trình và cách nhóm áp dụng trong mô hình này. Dẫn nguồn ngay tại nhận định được hỗ trợ.

- **2.1. Định tuyến đa đường.** Phân biệt tìm tập đường ngắn nhất với gán luồng vào từng đường. Mỗi liên kết hoạt động có chi phí 1.
- **2.2. Cân bằng tải trong mạng IP.** Với tốc độ phân vào nhánh $i$ là $L_i$ và dung lượng nút thắt là $C_i$, mục tiêu là các tỷ số $L_i/C_i$ xấp xỉ nhau.
- **2.3. Định tuyến đơn đường làm đối chứng.** Dijkstra chọn một đường ngắn nhất, ưu tiên ID nhỏ nhất khi hòa.
- **2.4. Định tuyến đa đường đồng chi phí (ECMP).** Mỗi đường trong tập $k$ đường đủ điều kiện nhận $1/k$ miền băm.
- **2.5. Định tuyến đa đường có trọng số (WCMP).** Nhóm chọn trọng số $C_i/\sum_j C_j$ trên tập đường đủ điều kiện. Trọng số không tự điều chỉnh theo mức nghẽn.
- **2.6. Phân phối lưu lượng theo luồng.** Mô tả cách băm bộ năm trường của luồng tại nguồn và chọn khoảng trọng số tích lũy. Giải thích vì sao tỷ trọng byte thực đo có thể lệch khỏi tỷ trọng miền băm với 120 luồng.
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

- **3.4.1. Cân bằng tải.** PTD dùng byte IP phân tại S trước hàng đợi. JFI dùng $x_i=B_i/C_i$ với $B_i$ là số byte phân cho nhánh $i$ trong cùng khoảng đo. MLU là tỷ lệ thời gian bận cao nhất trong các chiều liên kết.
- **3.4.2. Hiệu năng truyền tải.** Thông lượng IP toàn lượt bằng $8B_{rx}/(97\times 10^6)$ Mbps, với $B_{rx}$ là tổng số byte IP nhận được kể cả trong 2 giây chờ. Nêu cách tính độ trễ, PDR và jitter từ bộ đếm luồng. PDR từng pha phân nhóm gói theo thời điểm phát.
- **3.4.3. Phục hồi lưu lượng.** Mỗi lượt S4 dùng thông lượng IP trung bình trong $[40,50)$ giây làm mốc riêng. Từ giây 50, tìm ba khoảng 100 ms liên tiếp đầu tiên mà từng khoảng đạt ít nhất 90% mốc. RT tính từ lúc lỗi đến đầu chuỗi đạt ngưỡng. Nêu cách xử lý lượt không gián đoạn, chưa phục hồi hoặc thiếu mốc.

### 3.5. Kịch bản mô phỏng

| Mục | Điều kiện khảo sát | Số cấu hình |
|---|---|---:|
| 3.5.1. Thay đổi tải lưu lượng (S1) | Tải 5–70 Mbps, bước 5 Mbps, ba nhánh 10/20/30 Mbps | 14 |
| 3.5.2. Thay đổi cấu hình đường đi (S2) | 2–5 nhánh, tải 45 Mbps, tổng dung lượng 60 Mbps, tỷ số lớn nhất/nhỏ nhất bằng 3 | 4 |
| 3.5.3. Thay đổi mức chênh lệch dung lượng (S3) | H0–H4 trên ba nhánh, tổng dung lượng 60 Mbps, tải 45 Mbps. H2-delay thay đổi trễ từng liên kết theo nhánh thành 5/10/15 ms | 6 |
| 3.5.4. Phân phối lại tải khi liên kết gặp sự cố (S4) | Tải 8, 15, 30, 45 Mbps trên ba nhánh 10/10/30 Mbps. Ngắt hai chiều R1–R2 của P1 lúc 50 s đến cuối lượt, thông báo tới S lúc 50,1 s | 4 |

Ghi đầy đủ dung lượng từng nhánh ở S2 và S3 theo mục 7 của thiết kế.

**Ba hình minh họa dự kiến**

Ghi rõ các tỷ lệ lý thuyết trong hình để phân biệt với số liệu thực nghiệm ở phần IV.

1. **Sơ đồ mạng** — tám nút, ba đường độc lập từ S đến D.
2. **Phân phối lưu lượng của ECMP và WCMP** — tỷ lệ miền băm trên ba nhánh 10/20/30 Mbps.
3. **Sự cố liên kết và phân phối lại lưu lượng** — ba giai đoạn trước lỗi, chờ thông báo và sau khi cập nhật đường đi.

## IV. KẾT QUẢ VÀ THẢO LUẬN

### 4.1. Ảnh hưởng của tải lưu lượng (S1)

Với mỗi phương pháp, tìm mức tải nhỏ nhất đã thử có ít nhất một lượt mất gói. Ghi số lượt mất gói trên tổng số lượt tại mức đó. Nêu thông lượng IP trung bình cao nhất trong các mức đã đo và tải UDP tương ứng. Đọc MLU cùng PDR, độ trễ và jitter để nhận diện dấu hiệu nghẽn. Bước tải 5 Mbps giới hạn độ chính xác khi xác định điểm bắt đầu nghẽn.

### 4.2. Ảnh hưởng của cấu hình đường đi đến cân bằng tải (S2)

So sánh ECMP và WCMP trong từng cấu hình bằng PTD, JFI, MLU, thông lượng và PDR. Sau đó đối chiếu các cấu hình 2–5 đường. Số đường và dung lượng từng nhánh cùng thay đổi nên chưa thể tách riêng tác động của số đường.

### 4.3. Ảnh hưởng của chênh lệch dung lượng (S3)

**Trọng tâm của báo cáo.** Dùng kết quả đối chiếu ánh xạ luồng H0 ở mục 11 của tài liệu dự án và so sánh các chỉ số khi dung lượng bằng nhau. Với H1–H4, giải thích mức lệch của PTD so với tỷ trọng dung lượng và đối chiếu JFI, MLU với thông lượng, PDR. Xác định khi nào phân tải cân bằng hơn đi kèm lợi ích đầu cuối và khi nào chênh lệch hiệu năng nhỏ.

Với H2, vẽ ba nhóm cột P1, P2, P3. Mỗi nhóm đặt tỷ trọng dung lượng lý tưởng (lần lượt 16,67%, 33,33%, 50,00%) cạnh PTD thực đo của ECMP và WCMP. Nếu dùng biểu đồ mặc định thiếu mốc lý tưởng, bổ sung bảng đối chiếu ở mục 3 của README. So sánh riêng H2-delay với H2 về thông lượng, độ trễ và jitter.

### 4.4. Phân phối lại tải khi liên kết gặp sự cố (S4)

Đối chiếu PTD, JFI, MLU và PDR trước lỗi, trong 100 ms chờ thông báo và sau cập nhật. Kiểm tra nguồn ngừng phân tải cho P1 sau thông báo. So sánh tỷ trọng trên P2 và P3 với dung lượng còn lại 10 và 30 Mbps.

Ở từng mức tải, đặt mốc trước lỗi và số lượt theo từng trạng thái cạnh RT trung bình của những lượt phục hồi sau gián đoạn. Đối chiếu với thông lượng tuyệt đối theo thời gian và PDR sau cập nhật. Giải thích vì sao hai phương pháp có thể khác thứ tự khi xét tỷ lệ đạt ngưỡng riêng và hiệu năng thực tế sau lỗi.

### 4.5. So sánh tổng hợp và giới hạn nghiên cứu

Tổng hợp theo RQ1–RQ3. Với mỗi câu hỏi, chọn kết quả định lượng tiêu biểu, chỉ rõ điều kiện, cơ chế giải thích và giới hạn của nhận xét. Liên hệ S3 với S1 để phân biệt mức cân bằng tải và lợi ích đầu cuối. Dùng S2 để xem nhận xét còn đúng ở cấu hình nào. Với S4, phân biệt phân phối lại tải và phục hồi thông lượng.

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
| IV. Kết quả và thảo luận | So sánh và giải thích kết quả, ưu tiên S3 | 8–10 |
| V. Kết luận | Kết luận từ kết quả mô phỏng | 1 |
| Tài liệu tham khảo | Tài liệu tham khảo | 1 |

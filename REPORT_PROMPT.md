# Yêu cầu viết báo cáo đồ án môn Truyền thông dữ liệu

**Đánh giá hiệu năng định tuyến đa đường với ECMP và WCMP trong mạng IP có dây bằng mô phỏng ns-3**

**English report title** · Performance Evaluation of ECMP and WCMP Multipath Routing in Wired IP Networks Using ns-3

Viết toàn bộ báo cáo bằng tiếng Anh theo [đề cương](REPORT_OUTLINE.md), khoảng 20–25 trang, gồm Tóm tắt, năm phần chính và Tài liệu tham khảo. Dùng tiếng Anh cho tiêu đề, nội dung, tên bảng, chú thích hình và nhãn biểu đồ. Giữ nguyên tên riêng, chữ viết tắt chuyên ngành, mã kịch bản, ký hiệu, đơn vị và nhan đề gốc của nguồn trích dẫn. Dùng văn phong khoa học, giải thích thuật ngữ khi xuất hiện lần đầu. Trình bày nguyên lý và công thức cần thiết. Không đưa mã nguồn, tên hàm, đường dẫn tệp, lệnh chạy hoặc quy trình làm việc với AI vào bài.

> Trong mạng IP có dây, việc chọn định tuyến đơn đường, ECMP hay WCMP ảnh hưởng thế nào đến hiệu năng đầu cuối khi tải hoặc cấu hình đường đi thay đổi và đến khả năng phục hồi thông lượng sau sự cố liên kết?

Dùng ba câu hỏi con ở mục 1.3 của đề cương để tổ chức lập luận. Phần IV trình bày theo S1–S4, mục 4.5 tổng hợp theo RQ1–RQ3 và phần V trả lời từng câu. Viết phần Tóm tắt sau cùng. Tập trung vào hiệu năng truyền dữ liệu khi sử dụng định tuyến đa đường. Trình bày kết quả đầu cuối trước, sau đó dùng phân bố lưu lượng và mức sử dụng liên kết để giải thích. Các thí nghiệm không đo thời gian chạy hay chi phí tính toán của thuật toán.

## 1. Xác định phạm vi và nguồn bằng chứng

- Đọc [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md), mục 1–10 về thiết kế, môi trường, công thức và cách đo. Dùng mục 11 để nhận biết trạng thái và phiên bản dữ liệu, mục 12 để tìm nguồn tham khảo ban đầu. Xem thêm [README.md](README.md), mục 3 về các bảng kết quả. Đối chiếu với `scratch/` và `scripts/` khi có mã nguồn. Chỉ sử dụng dữ liệu đã bàn giao, không chạy mô phỏng.
- Giữ bốn kịch bản, tám chỉ số và cách tổng hợp đã duyệt. So sánh ECMP và WCMP theo luồng với đối chứng đơn đường trên các nhánh độc lập, với 120 luồng UDP cùng tốc độ. Cả ba cấu hình dùng Dijkstra để xác định tập đường ngắn nhất. Nhãn Dijkstra trong bảng kết quả chỉ đối chứng chọn một đường có ID nhỏ nhất khi hòa chi phí.
- Trình bày WCMP như một phương pháp đã công bố. Giải thích lựa chọn của nhóm khi chia miền băm theo dung lượng nút thắt, so với chia đều ở ECMP. Nêu cách dùng cùng hàm băm, bộ năm trường và seed trong mỗi cặp. Phân biệt tỷ trọng miền băm lý thuyết với tỷ trọng byte đo được.
- Dùng bảng trong `analysis/main/` cùng hình trong `figures/main/flows-120/`. Nếu nhận dữ liệu từng kịch bản, dùng `results/main/<kịch bản>/comparison/` và `figures/<kịch bản>/flows-120/` cùng phiên bản. Tránh đếm hai lần một lượt có mặt trong cả hai bộ. Không lấy số kiểm thử cũ, dự đoán hay nhận xét sơ bộ làm kết quả chính.

## 2. Kiểm tra dữ liệu trước khi viết phần IV

| Nguồn | Cách sử dụng |
|---|---|
| `coverage.csv` | Kiểm tra đúng cấu hình, `flows=120`, Dijkstra/ECMP/WCMP lần lượt 1/20/20 lượt, `paired=True` và `complete=True`. Bộ đầy đủ gồm S1 14, S2 4, S3 6, S4 4, tổng 28 cấu hình và 1.148 lượt. |
| `compare.csv`, `metrics.csv` | So sánh cùng kịch bản, cấu hình, số đường và tải. Kiểm tra trung bình, số mẫu hợp lệ, khoảng tin cậy và số lượt theo trạng thái bằng bảng chi tiết. |
| `runs.csv` | Tra từng thuật toán, seed và lượt để kiểm tra mất gói, mốc trước lỗi, RT và trạng thái. |
| `distribution.csv`, `phase_metrics.csv` | Tra PTD theo đường và pha, đối chiếu JFI, MLU và PDR cùng pha. Tổng PTD trên các đường xấp xỉ 100% khi có tải. |
| `timeline.csv` | Đọc thông lượng IP tại đích theo thời gian ở S4. Mỗi nhãn thời gian là đầu khoảng 100 ms. Đây là chuỗi trung bình qua các lượt. |

S1 ở 45 Mbps, S2 với ba đường và S3-H2 có cùng điều kiện. Đối chiếu các chỉ số theo cùng thuật toán, seed và lượt khi đủ dữ liệu. Dùng ba cấu hình để kiểm tra tính nhất quán, không gộp thành ba mẫu độc lập.

**Nếu dữ liệu thiếu hoặc mâu thuẫn**, ghi rõ cấu hình và bằng chứng còn thiếu trong bản nháp. Không tự tạo số liệu hoặc dùng dự đoán để lấp chỗ trống. Chỉ viết nhận xét từ các cấu hình đủ bộ đã đối chiếu. Nếu thiếu hình nhưng có bảng hợp lệ, dùng bảng hoặc đánh dấu vị trí hình cần bổ sung. Để mở kết luận phụ thuộc vào dữ liệu chưa xác minh. Không khẳng định đã kiểm tra tệp, từng luồng hoặc từng lượt khi chỉ có số tổng hợp.

## 3. Cách trình bày và diễn giải số đo

- Trong mục 3.3, mô tả 20 cặp seed và một lượt Dijkstra tất định. Đơn vị lặp là lượt mô phỏng. Các luồng và khoảng 100 ms trong một lượt không phải các lần lặp độc lập. Không thêm mục phân tích thống kê riêng.
- Với chỉ số chính, dùng trung bình ± nửa độ rộng khoảng tin cậy 95% theo t Student từ cột `_ci95`, kèm số lượt hợp lệ `_n`. Giữ N/A khi không đủ mẫu. Dijkstra chỉ báo giá trị đo. Các khoảng này mô tả từng phương pháp, không phải khoảng tin cậy của chênh lệch theo cặp. Không suy ra ý nghĩa thống kê hoặc sự tương đương từ mức chồng lấn của hai khoảng.
- Mở đầu mỗi kịch bản bằng điều cần kiểm tra. Đưa số đo của ECMP và WCMP cùng đối chứng đơn đường trong cùng điều kiện, nêu độ chênh và đơn vị, giải thích bằng cơ chế phân luồng rồi chỉ ra điều dữ liệu chưa xác định được. Dùng điểm phần trăm khi lấy hiệu hai tỷ lệ phần trăm. Tính từ số chưa làm tròn.
- Phân biệt kết quả đo, mốc tính theo lý thuyết và giả thuyết giải thích. Chẳng hạn, nếu JFI tăng mà PDR gần như giữ nguyên, hãy xem MLU và tải đầu vào trước khi giải thích. Không mặc định một phương pháp luôn tốt hơn.
- Minh họa cấu trúc mạng, miền băm và ba pha sự cố theo đề cương. Đánh số hình và bảng, ghi điều kiện đo, đơn vị, chú giải và ý nghĩa thanh sai số nếu có. Dẫn chiếu trong bài và giải thích điều người đọc cần nhận ra. Tách rõ hình minh họa lý thuyết khỏi biểu đồ thực nghiệm.

## 4. Phân tích từng kịch bản

### S1 · Hiệu năng đầu cuối khi tăng tải — RQ1

Đối chiếu thông lượng IP, độ trễ, PDR và jitter ở cùng mức tải. Tìm những mức mà thông lượng cao hơn đi kèm trễ lớn hơn hoặc tỷ lệ mất gói tăng. Nêu cả trường hợp các chỉ số gần nhau nếu dữ liệu cho thấy điều đó.

Với từng phương pháp, tìm mức tải nhỏ nhất có ít nhất một lượt `lost > 0` trong `runs.csv`. Ghi số lượt xảy ra mất gói trên tổng số lượt tại mức đó. Nếu đủ 14 mức đều không mất gói, ghi rõ phạm vi đã thử. Tránh suy ra ngưỡng chính xác giữa hai mức cách nhau 5 Mbps hoặc dựa vào PDR đã làm tròn.

Nêu thông lượng IP trung bình cao nhất trong các mức đã đo và mức tải tương ứng. Dùng MLU, PDR, độ trễ và jitter để lý giải dấu hiệu nghẽn. Tải đặt tại nguồn chỉ tính dữ liệu ứng dụng trong gói UDP. Thông lượng IP tính cả tiêu đề IP/UDP và các gói nhận trong thời gian chờ cuối. Dùng công thức đổi byte sang Mbps ở mục 3.4.1 của đề cương.

### S2 · Hiệu năng theo cấu hình đường đi — RQ2

Ghi số đường kèm dung lượng từng nhánh ở tải 45 Mbps. So sánh bốn chỉ số đầu cuối của ba cấu hình định tuyến trong cùng điều kiện trước khi đối chiếu xu hướng giữa các mạng. Dùng PTD, JFI và MLU để giải thích khác biệt. Số đường và phân bố dung lượng cùng thay đổi nên không quy toàn bộ khác biệt cho số đường.

### S3 · Hiệu năng khi dung lượng các đường khác nhau — RQ2

Lập bảng thông lượng IP, độ trễ, PDR và jitter của đối chứng đơn đường, ECMP và WCMP ở H2. Lấy giá trị từ `compare.csv` và khoảng tin cậy từ `metrics.csv`. Phân tích xu hướng H0–H4 theo cùng bốn chỉ số, sau đó dùng các bước sau để giải thích.

1. Ở H0, kiểm tra ánh xạ từng luồng của hai phương pháp theo cùng seed và lượt nếu có `mapping.csv`. Với bộ bàn giao trên GitHub, dùng kết quả đối chiếu đã ghi ở mục 11 của tài liệu dự án và nêu rõ nguồn xác nhận. Khi chỉ có bảng tổng hợp, giới hạn nhận xét ở các chỉ số quan sát được.
2. Với H1–H4, so sánh PTD tại nguồn trước hàng đợi với tỷ trọng dung lượng $100C_i/\sum_j C_j$ (%). JFI dùng byte phân cho từng nhánh chia cho dung lượng, kể cả nhánh khả dụng không nhận tải. Dùng JFI đã tổng hợp từ từng lượt, tránh tính lại từ PTD trung bình. MLU đo thời gian bận thực tế và tối đa là 100%, dù tải được phân có thể vượt dung lượng.
3. Ở H2, lấy `share_pct` theo `scenario=S3`, `config_id=H2`, `flows=120`, `phase=all`, phân theo `path_id` và `algorithm`. Trong mỗi nhóm cột P1, P2, P3, đặt mốc lý tưởng tương ứng 16,67%, 33,33%, 50,00% cạnh PTD của ECMP và WCMP. Hình mặc định thiếu cột lý tưởng. Nếu chưa có hình đúng yêu cầu, trình bày các giá trị trong bảng.
4. Kiểm tra trường hợp JFI tăng nhưng PDR giảm, chẳng hạn khi đối chiếu ECMP ở H3 và H4. Liên hệ tải phân vào từng nhánh với dung lượng còn lại. So sánh riêng H2-delay với H2 về thông lượng, độ trễ và jitter.

### S4 · Chuyển tuyến và phục hồi thông lượng sau sự cố liên kết — RQ3

Mở đầu bằng diễn biến thông lượng tại đích và PDR sau cập nhật. Phân biệt lúc ngắt liên kết, lúc nguồn nhận thông báo và lúc thông lượng phục hồi.

- Với từng tải 8, 15, 30 và 45 Mbps, đối chiếu PTD, JFI, MLU, PDR ở ba pha, tính từ đầu pha đến trước mốc cuối. Pha `pre` từ 1 đến 50 s, `gap` từ 50 đến 50,1 s và `post` từ 50,1 đến 98 s. PDR theo thời điểm phát gói, chuỗi thông lượng theo thời điểm nhận tại đích.
- Kiểm tra nguồn còn dùng ánh xạ cũ trong lúc chờ và ngừng phân byte mới cho P1 sau thông báo. JFI xét ba đường trước thông báo và chỉ P2, P3 sau thông báo. PTD cho biết tỷ trọng byte. Dùng mục 11 của tài liệu dự án để xác nhận ánh xạ trong pha chờ. Muốn mô tả cụ thể luồng nào đổi đường phải có ánh xạ từng luồng trước và sau cập nhật.
- Mỗi lượt có mốc `baseline_mbps` riêng trong $[40,50)$ giây. Nếu mốc bằng 0, ghi `no_baseline` và RT là N/A. Với mốc dương, từ giây 50 tìm ba khoảng 100 ms liên tiếp đầu tiên cùng đạt ít nhất 90% mốc. Tính RT từ lúc lỗi tới đầu chuỗi đạt ngưỡng. Không suy ra RT từng lượt từ đường thông lượng trung bình.
- Nếu ba khoảng đầu sau lỗi đều đạt, ghi `uninterrupted` và RT bằng 0 theo độ phân giải đo. Nếu chuỗi đạt bắt đầu muộn hơn, ghi `recovered`. Nếu hết mô phỏng chưa đạt, ghi `timeout` và RT là N/A. Báo số lượt ở cả bốn trạng thái, kiểm tra tổng bằng số lượt của phương pháp tại mức tải đó. RT trung bình chỉ gồm `recovered`, với `recovery_ms_n` bằng số lượt này. Nếu số lượt này bằng 0, ghi trung bình N/A.
- So sánh mốc trước lỗi, tỷ lệ đạt trạng thái phục hồi và RT có điều kiện với thông lượng tuyệt đối theo thời gian và PDR sau cập nhật. Ở 45 Mbps, lưu ý tổng dung lượng còn lại là 40 Mbps. Giải thích trường hợp phương pháp có mốc cao hơn khó đạt ngưỡng riêng dù vẫn truyền được nhiều hơn. Chỉ nhận định điều này xảy ra khi số liệu xác nhận.

## 5. Tổng hợp, trích dẫn và kiểm tra bản thảo

Ở mục 4.5, trả lời mỗi RQ bằng bằng chứng tiêu biểu và nêu điều kiện làm thay đổi nhận xét. Thảo luận giới hạn của luồng UDP cùng tốc độ, các nhánh độc lập, trọng số tĩnh, quy tắc phá hòa theo ID nhỏ nhất của Dijkstra và thông báo lỗi cố định 100 ms. Không diễn giải RT thành thời gian hội tụ của giao thức định tuyến.

Trích dẫn IEEE theo thứ tự xuất hiện. Ưu tiên công trình gốc, RFC và tài liệu ns-3 đúng phiên bản. Đọc nguồn để kiểm tra nhận định, tác giả hoặc tổ chức, tiêu đề, năm và DOI hoặc URL nếu có. Nếu chưa xác minh được, bỏ nhận định hoặc đánh dấu cần nguồn trong bản nháp. Không tạo thông tin thư mục. Dẫn kết quả của nhóm tới bảng hoặc hình tương ứng.

Trước khi bàn giao, tự rà soát và sửa bản thảo theo các điểm sau.

- [ ] Cả ba câu hỏi đều có bằng chứng ở phần IV hoặc ghi rõ phần còn thiếu. Kết luận và Tóm tắt chỉ dùng phát hiện đã trình bày.
- [ ] Đã so sánh hiệu năng đầu cuối với đối chứng đơn đường và giải thích khác biệt giữa ECMP và WCMP. Kết luận về phục hồi dựa trên cả thông lượng thực tế lẫn số lượt đạt ngưỡng riêng.
- [ ] Số liệu trong văn bản, hình và bảng khớp về cấu hình, tải, pha, đơn vị, số mẫu và độ chính xác khi làm tròn.
- [ ] Mốc lý thuyết, số đo và giả thuyết giải thích được phân biệt rõ. Đã xét cả trường hợp chênh lệch nhỏ hoặc trái kỳ vọng.
- [ ] Mỗi trích dẫn có mục tương ứng trong Tài liệu tham khảo và mọi tài liệu liệt kê đều được sử dụng. Bản hoàn chỉnh không chứa ghi chú chờ dữ liệu hay nguồn chưa xác minh.

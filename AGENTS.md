# Ngữ cảnh dự án

**Đề tài** · Đánh giá hiệu năng định tuyến đa đường với ECMP và WCMP trong mạng IP có dây bằng mô phỏng ns-3

Đánh giá hiệu năng truyền dữ liệu đầu cuối và khả năng phục hồi thông lượng. Dùng phân bố lưu lượng và mức sử dụng liên kết để giải thích kết quả. Cả ba cấu hình dùng Dijkstra để xác định tập đường ngắn nhất. Cấu hình đơn đường là đối chứng cho ECMP và WCMP theo luồng.

Đọc [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md) trước khi tiếp tục công việc. Xem trạng thái phê duyệt và các điểm còn mở ở mục 1.

Khi hướng dẫn kiểm tra từ đầu, đi theo thứ tự môi trường ns-3 và Python, mạng 8 nút với 3 đường đi, Dijkstra đơn đường và 4 chỉ số FlowMonitor (Throughput, Delay, PDR, Jitter), sau đó ECMP và WCMP theo hướng A.

## Bắt buộc cập nhật tiến độ

Ngay khi hoàn thành từng công việc, phải cập nhật [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md) trước khi chuyển sang việc tiếp theo hoặc báo hoàn thành cho người dùng. Không đợi đến cuối phiên hay chờ người dùng nhắc.

Ghi rõ việc đã làm, kết quả kiểm tra (hoặc phần chưa kiểm tra), điểm còn mở và bước tiếp theo nếu có. Cập nhật trực tiếp các mục liên quan để tránh thông tin cũ mâu thuẫn với trạng thái mới.

## Cách phối hợp khi lập trình

Mặc định trợ lý viết, sửa, refactor và rà soát mã nguồn bằng cách đọc mã. Người dùng tự biên dịch và chạy thử. Trợ lý không tự chạy build, mô phỏng, kiểm thử hay chương trình phân tích/vẽ biểu đồ, trừ khi người dùng yêu cầu rõ ràng.

Quy trình phối hợp sau mỗi thay đổi:

1. Trợ lý hướng dẫn người dùng chạy từng lệnh và nêu đầu ra cần gửi lại.
2. Người dùng chạy trên máy của mình và dán kết quả hoặc thông báo lỗi vào cuộc trò chuyện.
3. Trợ lý đối chiếu đầu ra với cấu hình, công thức và mốc đã xác minh, giải thích phần đúng, bất thường hoặc chưa đủ dữ liệu. Khi có lỗi, sửa mã nếu cần và hướng dẫn người dùng chạy lại bước liên quan.
4. Ghi vào PROJECT_CONTEXT.md phiên bản nào đã được kiểm tra, kết quả người dùng cung cấp và phần còn chờ kiểm tra. Không dùng kết quả bản trước để xác nhận bản mới.

Khi bàn giao, hướng dẫn người dùng bằng tiếng Việt để họ có thể tự chạy và hiểu kết quả. Nêu thư mục làm việc, cách kích hoạt môi trường, lệnh chạy, tham số cần chú ý và nơi xem đầu ra. Khi có kết quả thực tế, dùng kết quả đó để giải thích ý nghĩa, đơn vị của các chỉ số liên quan, cách nhận biết kết quả đúng hoặc bất thường và giới hạn của kết luận. Phân biệt rõ kết quả đo với dự đoán.

## Chạy mô phỏng thủ công

Không tạo hoặc dùng `run.sh` hay script chạy thay các bước mô phỏng. Người dùng chạy từng lệnh riêng. Khi hướng dẫn, trình bày lần lượt cách vào thư mục làm việc, kích hoạt môi trường, đồng bộ mã nếu cần, biên dịch, chạy và đọc kết quả. Giải thích mục đích từng lệnh, tham số và dấu hiệu chạy đúng để người dùng tự thực hành.

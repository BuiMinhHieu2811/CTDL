# KẾT LUẬN

## Kết quả đạt được

Báo cáo đã mô hình hóa bài toán kết nối đàn drone trình diễn thành bài toán cây khung nhỏ nhất trên đồ thị ba chiều, cài đặt đầy đủ các thao tác của đống nhị thức và ứng dụng vào hai thuật toán: Prim và hợp nhất nhiều đống cạnh. Các kết quả chính:

1. **Tính đúng đắn:** cả 7 cài đặt cho cùng tổng trọng số trên `26` đồ thị kiểm thử, các tính chất bất biến của đống nhị thức được kiểm tra qua hàng nghìn thao tác ngẫu nhiên.
2. **Phù hợp lý thuyết:** thời gian chạy Prim khớp với $(|V|+|E|)\lg|V|$ ($R^2 = 0{,}9976$); số cây trong danh sách gốc không vượt quá $\lfloor \lg n \rfloor + 1$; số vòng lặp `UNION` mỗi lần chèn bám sát $\frac{1}{2}\lg n$.
3. **Đáp ứng yêu cầu thực tế:** với `10.000` drone, Prim dùng đống nhị thức mất khoảng `5,5 ms` cho phần tìm cây khung, dưới ngưỡng $50\text{ ms}$.
4. **Hiểu đúng thế mạnh của cấu trúc dữ liệu:** đống nhị thức vượt trội ở phép `UNION` và luôn cần ít phép so sánh khóa hơn đống nhị phân trong các thí nghiệm đã thực hiện, nhưng đống nhị phân vẫn nhanh hơn về thời gian trong thuật toán Prim nhờ lưu trữ liên tiếp trong bộ nhớ.
5. **Phần mở rộng:** mô hình trọng số xét dung lượng pin và cơ chế khôi phục cục bộ cho kết quả đúng tối ưu trong mọi trường hợp đã thử, nhanh hơn chạy lại Prim khi tỉ lệ hỏng không quá $2\%$.

## Hạn chế

- **Cây khung nhỏ nhất không tối ưu độ trễ.** Cây tối ưu tổng trọng số có thể rất sâu (`417` chặng với đội hình cầu $N = 5.000$), nên lệnh tới các drone xa gốc phải qua nhiều lần chuyển tiếp. Ứng dụng thực tế cần ràng buộc thêm số chặng.
- **Cây không có đường dự phòng.** Mỗi drone trung chuyển hỏng đều làm đứt một nhánh cho tới khi khôi phục xong; trường hợp chính drone gốc hỏng chưa được xử lý.
- **Mô hình tĩnh và lý tưởng.** Tọa độ được coi là cố định trong lúc tính, chưa xét vật cản, nhiễu sóng hay sai số định vị; dữ liệu đều là mô phỏng.
- **Hệ số $\beta$ của mô hình pin phải chọn thủ công** theo từng đội hình; với hệ số mặc định, hiệu quả trên đội hình xoắn ốc và ngẫu nhiên còn thấp.
- **Thuật toán hợp nhất nhiều đống cạnh chưa đạt ngưỡng thời gian ở quy mô lớn:** với đống nhị thức, đàn `4.000` drone mất khoảng `53 ms`, hơi vượt $50\text{ ms}$, một phần do phải cấp phát và giải phóng một nút cho mỗi cạnh.
- **Phép đo thời gian** chỉ thực hiện trên một máy tính xách tay và chỉ tính phần tìm cây khung, không gồm bước dựng đồ thị từ tọa độ. Đồ thị mô phỏng có giới hạn số cạnh giữ lại ở mỗi drone, nên ở đội hình đa cụm rất dày cây khung tìm được là tối ưu trên đồ thị đã giới hạn này.

## Hướng phát triển

- Bổ sung ràng buộc số chặng hoặc bậc tối đa để cân bằng giữa tổng năng lượng và độ trễ truyền lệnh.
- Dựng sẵn cây khung và đống cạnh cho từng nhóm drone (có thể song song) rồi mới gộp bằng `UNION`, tận dụng trực tiếp cấu trúc nhóm khi cất cánh.
- Cấp phát nút đống nhị thức từ một vùng nhớ liên tiếp để giảm chi phí cấp phát động và cải thiện khả năng tận dụng bộ nhớ đệm.
- Tự động chọn $\beta$ theo đặc điểm hình học của đội hình, và bầu drone gốc thay thế khi drone gốc gặp sự cố.

---

# TÀI LIỆU THAM KHẢO

1. Bài giảng môn học *Cấu trúc dữ liệu và Giải thuật nâng cao*: `Lecture 9-BinomHeaps.ppt` (Các đống hợp nhất được, Đống nhị thức và Thuật toán tìm cây khung nhỏ nhất).
2. T. H. Cormen, C. E. Leiserson, R. L. Rivest, C. Stein (2001), *Introduction to Algorithms*, 2nd Edition, MIT Press (Chương 19: Binomial Heaps).
3. J. Vuillemin (1978), *"A data structure for manipulating priority queues"*, Communications of the ACM, Vol. 21, No. 4, pp. 309–315.
4. R. C. Prim (1957), *"Shortest connection networks and some generalizations"*, Bell System Technical Journal, Vol. 36, No. 6, pp. 1389–1401.
5. M. L. Fredman, R. E. Tarjan (1987), *"Fibonacci heaps and their uses in improved network optimization algorithms"*, Journal of the ACM, Vol. 34, No. 3, pp. 596–615.
6. H. T. Friis (1946), *"A Note on a Simple Transmission Formula"*, Proceedings of the IRE, Vol. 34, No. 5, pp. 254–256.

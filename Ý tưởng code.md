# Ý tưởng:
    1. bố cục class: 
        * class Món ăn{
            mã món
            tên món
            giá tiền
            mô tả
        }
        * class bàn ăn{
            số của bàn
            trạng thái (trống, đang có khách, đã đặt trước) dùng enum
        }
        ** Nên để bàn ăn quản lí đơn hàng **
        * class đơn hàng{ //lưu danh sách các món khách gọi
            mã đơn hàng
            ...
        }
        * class nhân viên và quản lý đc kế thừa từ người
    2. Tính năng:
        Cho nhân viên:
            + Hiển thị danh sách bàn. Có người thì màu đỏ, đã đặt trc thì màu vàng, bàn trống thì màu xanh (link hướng dẫn đổi màu chữ: https://gemini.google.com/share/014ed31e5913)
DONE        + Nhập số bàn - hiện menu - nhập món 
            + Chuyển bàn: vd chuyển từ bàn số 3 đến bàn số 6
            + Thanh toán (và xuất file bill.txt nếu đc)
            + Tính tổng doanh thu trong ngày.
            + Cho nhập mã giảm giá nếu khách hàng có. Trừ vào bill.
        Cho Khách hàng:
            + Đặt bàn
            + Đánh giá
        Cho quản lý:
            +Đăng nhập vào hệ thống, nhập pass để vào
DONE        +Thêm/xóa món ăn, đổi giá
            +Tính tổng thu đc trong ngày, giữ liệu phải lưu vào file txt để giữ lại sau khi tắt chương trình
            +Chấm công, thêm/xóa nhân viên
    
    Lưu ý code{
        +giải phóng bộ nhớ của bàn ăn khi đã ăn xong
        ...
    }
    * Chức năng thanh toán: tạo mã QR, in QR lên màn hình -> Hệ thống đang chờ thanh toán... Bấm Enter sau khi đã chuyển khoản thành công (kiểu nhân viên bấm xác nhận đã thanh toán)
    * Lưu tất cả xuống file. Dữ liệu món ăn, danh sách nhân viên, tổng số bill, tổng doanh thu.
    * Che mật khẩu khi đăng nhập dành cho quản lí và nhân viên. (Link hướng dẫn: https://gemini.google.com/share/4fe2f546abdd)
    * Tạo tài khoản cho quản lí, nhân viên, khách hàng (tích điểm, chỉ cho quản lí hoặc nhân viên quản lí)
    * Làm thêm cái gọi thêm món
    * Có thể thêm loại bàn ăn VIP PRO
    * Khi order hệ thống sẽ cập nhập độ ưu tiên cho bàn gọi món trước
    ** Nếu gán cho mỗi khách hàng là mỗi id (thêm khách thì id + 1). Rứa nếu tới 199999 ròi thì răn
     ** Mật khẩu xác nhận để đăng kí tài khoản dành cho NV và QL là NV2026
    Bach:
        ghifileKHACHHANG
        ghifileNHANVIEN
        ghifileQUANLY
        dangky
        docfileKH
        docfileNV
        docfileQL
        goimon
    * Sửa lại, chỉ đọc file khi bắt đầu hàm main. Không đọc file ở trong các hàm
    * Làm thêm hàm setup bàn, kiểu thêm bàn, chỉnh sửa sức chứa, hoặc xóa bàn
    ** Mật khẩu xác nhận để đăng kí tài khoản dành cho NV và QL là NV2026
    *quản lí thực đơn bị lỗi thoát
    

-đang làm chức năng gọi món cho bàn nào đó của nhân viên quản lý, sau đó thanh toán, sau khi thanh toán xong thì xóa hết các món mà bàn đã chọn để khách sau vô
-override ham thong tin
-LÀM ĐỦ 4 CHỨC NĂNG CỦA OOP

chinrh lai display menu
chao Ken bi loi
Ten - Id lech so voi chuc nang quan li
chinh lai quan li ban an
mat khau phai nhan 2 lan moiw thoat duoc (nhan enter xong phai nhan 1 nut nao do nua)
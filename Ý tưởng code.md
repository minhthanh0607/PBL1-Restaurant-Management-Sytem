ý tưởng:
-Bách       Ↄ
    bố cục class{
        class Món ăn{
            mã món
            tên món
            giá tiền
            mô tả
        }
        class bàn ăn{
            số của bàn
            trạng thái (trống, đang có khác, đã đặt trước) dùng enum
        }
        class đơn hàng{ //lưu danh sách các món khách gọi
            mã đơn hàng
            ...
        }
        class nhân viên và quản lý đc kế thừa từ người
    }
    Tính năng{
        Cho nhân viên:
            +Hiển thị danh sách bàn. Có người thì màu đỏ, đã đặt trc thì màu vàng, ko ng thì màu xanh
            +Nhập số bàn - hiện menu - nhập món
            +Chuyển bàn: vd chuyển từ bàn số 3 đến bàn số 6
            +Thanh toán (và xuất file bill.txt nếu đc)
        Cho quản lý:
            +Đăng nhập vào hệ thống, nhập pass để vào
            +Thêm/xóa món ăn, đổi giá
            +Tính tổng thu đc trong ngày, giữ liệu phải lưu vào file txt để giữ lại sau khi tắt chương trình
            +Chấm công, thêm/xóa nhân viên
    }
    Lưu ý code{
        +giải phóng bộ nhớ của bàn ăn khi đã ăn xong
        ...
    }

-Ken
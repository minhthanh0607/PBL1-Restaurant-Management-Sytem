#include <bits/stdc++.h>
#include <math.h>
#include <fstream>
#include <vector>
#include <iostream>
#include <chrono>
#include <conio.h>
using namespace std;
using namespace std::chrono;

class people{
    protected:
        string ten;
        int tuoi;
        long long uID;
        enum Kieugioitinh{Nam = 1, Nu = 2};
        Kieugioitinh gioitinh;
        string password;
        long long phone;
    public:
        void changeMK(string mk){
            password = mk;
        }
        string getMK(){
            return password;
        }
        virtual void doimatkhau(){
            cout <<"Đổi mật khẩu không thành công vì không thể xác định danh tính!!!" << endl;
        }
        virtual void thongtin(){
            cout << left << setw(30) << "1. Họ và Tên: " << ten << endl;
            cout << left << setw(30) << "2. Tuoi: " << tuoi << endl;
            cout << left << setw(30) << "3. uID: " << uID << endl;
            cout << left << setw(30) << "4. Gioi tinh: ";
            if(gioitinh == Nam){
                cout <<"Nam" << endl;
            }
            else cout <<"Nu" << endl;
            cout << left << setw(30) << "5. Số điện thoại: " << phone << endl;
        }
};

class KhachHang : public people{
    private:
        int diem;
    public:
        int getDiem(){
            return diem;
        }
        friend istream& operator >>(istream&, KhachHang khac);
        KhachHang& operator =(const KhachHang kh1){
            ten = kh1.ten;
            tuoi = kh1.tuoi;
            uID = kh1.uID;
            gioitinh = kh1.gioitinh;
            phone = kh1.phone;
            diem = kh1.diem;
            return *this;
        }
        void doimatkhau() override{
            cout <<"-------------------------------ĐỔI MẬT KHẨU-------------------------------" << endl;
            string mk;
            int k;
            cout <<"Bạn có chắc chắn muốn đổi mật khẩu không? (1.Đồng ý, 2.Không đồng ý): "; 
            do{
                cin >> k;
                cin.ignore();
                if(k == 1){
                    int n = 3;
                    cout <<"Nhập mật khẩu cũ của bạn: "; getline(cin,mk);
                    while(mk != this->getMK()){
                        n -= 1;
                        if(n <= 0){
                            int thoi_gian_khoa = 10;
                            cout <<"Bạn đã nhập sai quá nhiều lần" << endl;
                            for(int i = thoi_gian_khoa; i > 0; i--){
                                cout <<"\rVui lòng thử lại sau: " << i << " giây..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            n = 2;
                            cout <<"\nĐã hết thời gian khoá. Bạn có thể nhập lại mật khẩu (Vui lòng ấn 'x' để thoát): ";
                            getline(cin,mk);
                            if(mk == "x") return;
                        }
                        cout <<"Mật khẩu không chính xác. Vui lòng nhập lại (bạn còn " << n << " lần thử): ";
                        getline(cin, mk);
                    }
                    string mkmoi, mkxacnhan;
                    cout <<"Nhập mật khẩu mới: "; getline(cin,mkmoi);
                    cout <<"Xác nhận lại mật khẩu mới: "; getline(cin,mkxacnhan);
                    if(mkmoi == mkxacnhan){
                        changeMK(mkxacnhan);
                    }
                    else{
                        while(mkmoi != mkxacnhan){
                            cout <<"Mật khẩu không khớp. Vui lòng nhập lại!!!" << endl;
                            cout <<"Nhập mật khẩu mới: "; getline(cin,mkmoi);
                            cout <<"Xác nhận lại mật khẩu mới: "; getline(cin,mkxacnhan);
                        }
                    }
                    cout <<"---------------------ĐỔI MẬT KHẨU THÀNH CÔNG---------------------" <<endl;
                }
                else if(k == 2){
                    cout <<"Vui lòng ấn ENTER để quay lại Menu chức năng!";
                    getch();
                    return;
                }
                else{
                    cout <<"---------------Thao tác không hợp lệ----------" << endl;
                    cout <<"Vui lòng nhập lại (1.Đồng ý, 2.Không đồng ý): ";
                }
            }while(k != 1 && k != 2);
        }
};

class NhanVien : public people{
    private:
        float LuongCoBan;
        int SoCaLamViec;
        bool TrangThaiLamViec;
    public:

};

class QuanLy : public people{
    private:
        float LuongCung;
    public:

};

enum State{trong=1, DangCoKhach=2, DaDatTruoc=3};

class BanAn{
    private:
        int SoBan;
        State TrangThai; //trong=1, DangCoKhach=2, DaDatTruoc=3
    public:
};

class DonHang : public BanAn{
    private:
        float TongGiaTien;
        int IDDonHang;
    public:
};

class MonAn : public DonHang{
    private:
        int IDMon;
        string TenMon;
        float GiaTien;
    public:
};

int main(){
    vector<KhachHang> kh;
    vector<NhanVien> nv;
    vector<QuanLy> ql;
    vector<MonAn> mon;
    
}
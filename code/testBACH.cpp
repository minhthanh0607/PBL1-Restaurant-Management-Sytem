#include <bits/stdc++.h>
#include <math.h>
#include <fstream>
#include <vector>
#include <iostream>
#include <chrono>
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
        void getDiem(){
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
            cout <<"==============================ĐỔI MẬT KHẨU==============================" << endl;
            string mk;
            cout <<"Nhập mật khẩu cũ của bạn: "; getline(cin,mk);
            cin.ignore();
            while(mk != this->getMK){
                n -= 1;
                cout <<"Mật khẩu không chính xác. Vui lòng nhập lại (bạn còn " << n << " lần thử): ";
                getline(cin, mk);
                if(n <= 0){
                    int thoi_gian_khoa = 180;
                    cout <<"Bạn đã nhập sai quá nhiều lần" << endl;
                    for(int i = thoi_gian_khoa; i > 0; i--){
                        cout <<"\rVui lòng thử lại sau: " << i << "giây..." << flush;
                        this_thread::sleep_for(seconds(1));
                    }
                    
                }
            }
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

class DonHang{
    private:
        float TongGiaTien;
        int IDDonHang;
    public:
};

class MonAN : public DonHang{
    private:
        int IDMon;
        string TenMon;
        float GiaTien;
    public:
};


void displayMENU(){
    cout<<"                                      +--------------MENU--------------+"<<endl;
	cout<<"                                      |         1. Dang nhap           |"<<endl;
	cout<<"                                      |         2. Dang ki             |"<<endl;
    cout<<"                                      |         3. Thoat phan mem      |"<<endl;
	cout<<"                                      +--------------------------------+"<<endl;
}

int main(){

}
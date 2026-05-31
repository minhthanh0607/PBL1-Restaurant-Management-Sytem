#include <bits/stdc++.h>
#include <math.h>
#include <fstream>
#include <vector>
#include <iostream>
#include <chrono>
#include <conio.h>
using namespace std;
using namespace std::chrono;

enum Kieugioitinh{Nam = 1, Nu = 2};

class people{
    protected:
        string ten;
        int tuoi;
        long long uID;
        Kieugioitinh gioitinh;
        string password;
        long long phone;
    public:
        void changeMK(string mk){
            password = mk;
        }
        void setten(string ten){
            this-> ten;
        }
        void settuoi(int tuoi){
            this-> tuoi;
        }
        void setuID(long long uID){
            this-> uID;
        }
        void setgioitinh(Kieugioitinh gioitinh){
            this-> gioitinh;
        }
        void setphone(long long phone){
            this-> phone;
        }
        string getTen(){
            return ten;
        }
        int getTuoi(){
            return tuoi;
        }
        long long getuID(){
            return uID;
        }
        Kieugioitinh getGioitinh(){
            return gioitinh;
        }
        long long getPhone(){
            return phone;
        }
        bool checkMK(string mk){
            return password == mk;
        }
        virtual void thongtin(){
            cout << left << setw(30) << "1. Ho va Ten: " << ten << endl;
            cout << left << setw(30) << "2. Tuoi: " << tuoi << endl;
            cout << left << setw(30) << "3. uID: " << uID << endl;
            cout << left << setw(30) << "4. Gioi tinh: ";
            if(gioitinh == Nam){
                cout <<"Nam" << endl;
            }
            else cout <<"Nu" << endl;
            cout << left << setw(30) << "5. So dien thoai: " << phone << endl;
        }
        void doimatkhau(){
            cout <<"-------------------------------DOI MAT KHAU-------------------------------" << endl;
            string mk;
            int k;
            cout <<"Ban co chac chan muon doi mat khau khong? (1.Dong y, 2.Khong dong y): "; 
            do{
                cin >> k;
                cin.ignore();
                if(k == 1){
                    int n = 3;
                    cout <<"Nhap mat khau cu cua ban: "; getline(cin,mk);
                    while(checkMK(mk) == false){
                        n -= 1;
                        if(n <= 0){
                            int thoi_gian_khoa = 10;
                            cout <<"Ban da nhap sai qua nhieu lan" << endl;
                            for(int i = thoi_gian_khoa; i >= 0; i--){
                                cout <<"\rVui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            n = 2;
                            cout <<"\nDa het thoi gian khoa. Ban co the nhap lai mat khau (Vui long an 'x' de thoat): ";
                            getline(cin,mk);
                            if(mk == "x") return;
                        }
                        cout <<"Mat khau khong chinh xac. Vui long nhap lai (ban con " << n << " lan thu): ";
                        getline(cin, mk);
                    }
                    string mkmoi, mkxacnhan;
                    cout <<"Nhap mat khau moi: "; getline(cin,mkmoi);
                    cout <<"Xac nhan lai mat khau moi: "; getline(cin,mkxacnhan);
                    if(mkmoi == mkxacnhan){
                        changeMK(mkxacnhan);
                    }
                    else{
                        while(mkmoi != mkxacnhan){
                            cout <<"Mat khau khong khop. Vui long nhap lai!!!" << endl;
                            cout <<"Nhap mat khau moi: "; getline(cin,mkmoi);
                            cout <<"Xac nhan lai mat khau moi: "; getline(cin,mkxacnhan);
                        }
                    }
                    cout <<"---------------------DOI MAT KHAU THANH CONG---------------------" <<endl;
                }
                else if(k == 2){
                    cout <<"Vui long an ENTER de quay lai Menu chuc nang!";
                    getch();
                    return;
                }
                else{
                    cout <<"---------------Thao tac khong hop le----------" << endl;
                    cout <<"Vui long nhap lai (1.Dong y, 2.Khong dong y): ";
                }
            }while(k != 1 && k != 2);
        }
};

class KhachHang : public people{
    private:
        int diem;
    public:
        int getDiem(){
            return diem;
        }
        friend istream& operator >>(istream& in, KhachHang &khac){
            string mk;
            cout <<"Nhap uID: "; in >> khac.uID;
            cout <<"Nhap mk: "; in >> mk;
            khac.changeMK(mk);
            return in;
        }
        KhachHang& operator =(const KhachHang kh1){
            ten = kh1.ten;
            tuoi = kh1.tuoi;
            uID = kh1.uID;
            gioitinh = kh1.gioitinh;
            phone = kh1.phone;
            diem = kh1.diem;
            return *this;
        }
        
};

class NhanVien : public people{
    private:
        float LuongCoBan;
        int SoCaLamViec;
        bool TrangThaiLamViec;
    public:
        friend istream& operator >>(istream& in, NhanVien &khac){
                string mk;
                cout <<"Nhap uID: "; in >> khac.uID;
                cout <<"Nhap mk: "; in >> mk;
                khac.changeMK(mk);
                return in;
            }

};

class QuanLy : public people{
    private:
        float LuongCung;
    public:
        friend istream& operator >>(istream& in, QuanLy &khac){
            string mk;
            cout <<"Nhap uID: "; in >> khac.uID;
            cout <<"Nhap mk: "; in >> mk;
            khac.changeMK(mk);
            return in;
        }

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
// khach hang 1
// nhan vien 2
// quan ly 3
long long dangnhap(vector<KhachHang> khachhang, vector<NhanVien> nhanvien, vector<QuanLy> quanly){
    cout <<"=====================DANG NHAP=====================" << endl;
    long long id;
    string pw;
    int n = 0;
    int k = 3;
    do{
        if(n >= 1){
            cout <<"Ban nhap thong tin khong chinh xac!!! Moi ban nhap lai:" << endl;
        }
        cout <<"Moi ban nhap ID nguoi dung: "; cin >> id;
            cin.ignore();
        cout <<"Moi ban nhap mat khau: "; getline(cin,pw);
        //Nếu id là id của nhân viên => Check nhân viên
        if(id >= 200000 && id <= 299999){
            for(int i = 0; i < nhanvien.size(); i++){
                if(id == nhanvien[i].getuID() && nhanvien[i].checkMK(pw) == true){
                    cout <<"===============Chao" << nhanvien[i].getTen() << "==============" << endl;
                    return id;
                }
                else if(id == nhanvien[i].getuID() && nhanvien[i].checkMK(pw) == false){
                    while(nhanvien[i].checkMK(pw) == false){
                        k -= 1;
                        if(k <= 0){
                            int thoi_gian_khoa = 10;
                            cout <<"Ban da nhap sai qua nhieu lan" << endl;
                            for(int i = thoi_gian_khoa; i >= 0; i--){
                                cout <<"\rVui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            k = 2;
                            cout <<"\nDa het thoi gian khoa. Ban co the nhap lai mat khau (Neu muon quay lai Menu dang nhap vui long an 'x'): ";
                            getline(cin,pw);
                            if(pw == "x") return 0;
                            else if(nhanvien[i].checkMK(pw) == true){
                                cout <<"===============Chao mung" << nhanvien[i].getTen() << "==============" << endl;
                                return id;
                            }
                        }
                        cout <<"Ban da nhap sai mat khau!!! Moi ban nhap lai." << endl;
                        cout <<"Ban chi con " << k <<" lan thu!!!" << endl;
                        cout <<"Moi ban nhap lai mat khau: "; getline(cin,pw);
                    }
                    cout <<"===============Chao" << nhanvien[i].getTen() << "==============" << endl;
                    return id;
                }
            }
        }
        //Nếu id là quản lí => Check quản lí
        else if(id >= 300000 && id <= 399999){
            for(int i = 0; i < quanly.size(); i++){
                if(id == quanly[i].getuID() && quanly[i].checkMK(pw)){
                    cout <<"===============Chao" << quanly[i].getTen() << "==============" << endl;
                    return id;
                }
                else if(id == quanly[i].getuID() && quanly[i].checkMK(pw) == false){
                    while(quanly[i].checkMK(pw) == false){
                        k -= 1;
                        if(k <= 0){
                            int thoi_gian_khoa = 10;
                            cout <<"Ban da nhap sai qua nhieu lan" << endl;
                            for(int i = thoi_gian_khoa; i >= 0; i--){
                                cout <<"\rVui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            k = 2;
                            cout <<"\nDa het thoi gian khoa. Ban co the nhap lai mat khau (Neu muon quay lai Menu dang nhap vui long an 'x'): ";
                            getline(cin,pw);
                            if(pw == "x") return 0;
                            else if(quanly[i].checkMK(pw) == true){
                                cout <<"===============Chao mung" << quanly[i].getTen() << "==============" << endl;
                                return id;
                            }
                        }
                        cout <<"Ban da nhap sai mat khau!!! Moi ban nhap lai." << endl;
                        cout <<"Ban chi con " << k <<" lan thu!!!" << endl;
                        cout <<"Moi ban nhap lai mat khau: "; getline(cin,pw);
                    }
                    cout <<"===============Chao" << quanly[i].getTen() << "==============" << endl;
                    return id;
                }
            }
        }
        //Nếu id của Khách hàng => Check khách hàng
        else if(id >= 100000 && id <= 199999){
            for(int i = 0; i < khachhang.size(); i++){
                if(id == khachhang[i].getuID() && khachhang[i].checkMK(pw)){
                    cout <<"===============Chao" << khachhang[i].getTen() << "==============" << endl;
                    return id;
                }
                else if(id == khachhang[i].getuID() && khachhang[i].checkMK(pw) == false){
                    while(khachhang[i].checkMK(pw) == false){
                        k -= 1;
                        if(k <= 0){
                            int thoi_gian_khoa = 10;
                            cout <<"Ban da nhap sai qua nhieu lan" << endl;
                            for(int i = thoi_gian_khoa; i >= 0; i--){
                                cout <<"\rVui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            k = 2;
                            cout <<"\nDa het thoi gian khoa. Ban co the nhap lai mat khau (Neu muon quay lai Menu dang nhap vui long an 'x'): ";
                            getline(cin,pw);
                            if(pw == "x") return 0;
                            else if(khachhang[i].checkMK(pw) == true){
                                cout <<"===============Chao mung" << khachhang[i].getTen() << "==============" << endl;
                                return id;
                            }
                        }
                        cout <<"Ban da nhap sai mat khau!!! Moi ban nhap lai." << endl;
                        cout <<"Ban chi con " << k <<" lan thu!!!" << endl;
                        cout <<"Moi ban nhap lai mat khau: "; getline(cin,pw);
                    }
                    cout <<"===============Chao mung" << khachhang[i].getTen() << "==============" << endl;
                    return id;
                }
            }
        }
        n++;
    }while(n >= 1);
    return 0;
}
long long dangky(vector<KhachHang> &kh, vector<NhanVien> &nv, vector<QuanLy> &ql){
    cout<<"---------------------------------------DANG KI---------------------------------------"<<endl;
    cout<<"Ban muon dang ky tai khoan :\n";
    cout<<"1. Khach hang\n";
    cout<<"2. Nhan vien\n";
    cout<<"3. Quan ly\n";
    int k;string mk;
    do
    {
        cout<<"Vui long chon 1 hoac 2 hoac 3:";
        cin>>k; 
    }while(k!=1 && k!=2 && k!=3);
    if(k==1){
        KhachHang kh_temp;
        if(kh.size() == 0) {
            long long t = 100000;
            kh_temp.setuID(t);
        } else if(kh.size() != 0) {
            long long t= kh[kh.size()-1].getuID() + 1;
            kh_temp.setuID(t);
        }
        cout<<"0.ID dang nhap cua ban la:"<<kh_temp.getuID()<<endl;
        cin.ignore();
        cout<<"1.Nhap ten nguoi dung: "; string a;
        getline(cin,a); kh_temp.setten(a);
        cout<<"2.Nhap tuoi: "; int b;
        cin >> b; kh_temp.settuoi(b);
        cout<<"3.Nhap gioi tinh(Nam=1/Nu=2): "; int c;
        cin >> c; kh_temp.setgioitinh((Kieugioitinh)c);
        cout<<"4.Nhap SDT: ";long long d;
        cin >> d; kh_temp.setphone(d); cin.ignore();
        cout<<"5.Nhap mat khau: ";
        getline(cin,mk); kh_temp.changeMK(mk);
        cout<<"-------------------Ban dang ki tai khoan khach hang thanh cong-------------------\n";
    }
    if(k==2){
        NhanVien nv_temp;
        if(nv.size() == 0) {
            long long t = 100000;
            nv_temp.setuID(t);
        } else if(nv.size() != 0) {
            long long t= nv[nv.size()-1].getuID() + 1;
            nv_temp.setuID(t);
        }
        cout<<"0.ID dang nhap cua ban la:"<<nv_temp.getuID()<<endl;
        cin.ignore();
        cout<<"1.Nhap ten nguoi dung: "; string a;
        getline(cin,a); nv_temp.setten(a);
        cout<<"2.Nhap tuoi: "; int b;
        cin >> b; nv_temp.settuoi(b);
        cout<<"3.Nhap gioi tinh(Nam=1/Nu=2): "; int c;
        cin >> c; nv_temp.setgioitinh((Kieugioitinh)c);
        cout<<"4.Nhap SDT: ";long long d;
        cin >> d; nv_temp.setphone(d); cin.ignore();
        cout<<"5.Nhap mat khau: ";
        getline(cin,mk); nv_temp.changeMK(mk);
        cout<<"-------------------Ban dang ki tai khoan khach hang thanh cong-------------------\n";
    }
    if(k==3){
        QuanLy ql_temp;
        if(ql.size() == 0) {
            long long t = 100000;
            ql_temp.setuID(t);
        } else if(ql.size() != 0) {
            long long t= ql[ql.size()-1].getuID() + 1;
            ql_temp.setuID(t);
        }
        cout<<"0.ID dang nhap cua ban la:"<<ql_temp.getuID()<<endl;
        cin.ignore();
        cout<<"1.Nhap ten nguoi dung: "; string a;
        getline(cin,a); ql_temp.setten(a);
        cout<<"2.Nhap tuoi: "; int b;
        cin >> b; ql_temp.settuoi(b);
        cout<<"3.Nhap gioi tinh(Nam=1/Nu=2): "; int c;
        cin >> c; ql_temp.setgioitinh((Kieugioitinh)c);
        cout<<"4.Nhap SDT: ";long long d;
        cin >> d; ql_temp.setphone(d); cin.ignore();
        cout<<"5.Nhap mat khau: ";
        getline(cin,mk); ql_temp.changeMK(mk);
        cout<<"-------------------Ban dang ki tai khoan khach hang thanh cong-------------------\n";
    }
}
int main(){
    vector <KhachHang> khachhang(1);
    vector <NhanVien> nhanvien(1);
    vector <QuanLy> quanly(1);
    for(int i = 0; i < 1; i++){
        cout <<"Nhap nhan vien thu " << i+1 << endl;
        cin >> nhanvien[i];
    }
    for(int i = 0; i < 1; i++){
        cout <<"Nhap khach hang thu " << i+1 << endl;
        cin >> khachhang[i];
    }
    for(int i = 0; i < 1; i++){
        cout <<"Nhap quan ly thu " << i+1 << endl;
        cin >> quanly[i];
    }
    dangnhap(khachhang,nhanvien,quanly);
}
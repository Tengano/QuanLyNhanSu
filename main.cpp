#include <string>      // Thư viện xử lý chuỗi ký tự
#include <iostream>    // Thư viện nhập xuất cơ bản
#include <fstream>      // Thư viện đọc/ghi file
#include <vector>       // Thư viện vector
#include <iomanip>      // Thư viện định dạng xuất
#include <cstdlib>      // Thư viện tiện ích C

using namespace std;

// ==================== Khai báo lớp NhanVien ====================

// Lớp cơ sở trừu tượng cho nhân viên
class NhanVien {
protected:
    string hoTen;
    string maNhanVien;
    string ngaySinh;
    string gioiTinh;
    string queQuan;
    string ngayVaoCongTy;
    double luong;

public:
    // Hàm khởi tạo
    NhanVien();
    NhanVien(string ht, string mnv, string ns, string gt, string qq, string nvct, double l);
    
    // Destructor ảo để đảm bảo xóa đúng đối tượng khi dùng con trỏ lớp cơ sở
    virtual ~NhanVien();
    
    // Phương thức ảo thuần túy - lớp cơ sở trừu tượng
    virtual void hienThi() const = 0;
    virtual void display() const = 0;  // Hiển thị dạng bảng
    virtual string getLoaiNhanVien() const = 0;
    virtual void ghiFile(ofstream& file) const;
    virtual void docFile(ifstream& file);
    
    // Các hàm lấy giá trị
    string getHoTen() const { return hoTen; }
    string getMaNhanVien() const { return maNhanVien; }
    string getNgaySinh() const { return ngaySinh; }
    string getGioiTinh() const { return gioiTinh; }
    string getQueQuan() const { return queQuan; }
    string getNgayVaoCongTy() const { return ngayVaoCongTy; }
    double getLuong() const { return luong; }
    
    // Các hàm thiết lập giá trị
    void setHoTen(string ht) { hoTen = ht; }
    void setMaNhanVien(string mnv) { maNhanVien = mnv; }
    void setNgaySinh(string ns) { ngaySinh = ns; }
    void setGioiTinh(string gt) { gioiTinh = gt; }
    void setQueQuan(string qq) { queQuan = qq; }
    void setNgayVaoCongTy(string nvct) { ngayVaoCongTy = nvct; }
    void setLuong(double l) { luong = l; }
};

// Lớp nhân viên văn phòng
class NhanVienVanPhong : public NhanVien {
private:
    string phong;  // Phòng ban

public:
    NhanVienVanPhong();
    NhanVienVanPhong(string ht, string mnv, string ns, string gt, string qq, 
                   string nvct, double l, string p);
    
    void hienThi() const override;
    void display() const override;
    string getLoaiNhanVien() const override;
    void ghiFile(ofstream& file) const override;
    void docFile(ifstream& file) override;
    
    string getPhong() const { return phong; }
    void setPhong(string p) { phong = p; }
};

// Lớp công nhân sản xuất
class CongNhanSanXuat : public NhanVien {
public:
    CongNhanSanXuat();
    CongNhanSanXuat(string ht, string mnv, string ns, string gt, string qq,
                    string nvct, double l);
    
    void hienThi() const override;
    void display() const override;
    string getLoaiNhanVien() const override;
    void ghiFile(ofstream& file) const override;
    void docFile(ifstream& file) override;
};

// Lớp nhân viên đã chuyển đi
class NhanVienDaChuyen {
private:
    string hoTen;
    string maNhanVien;
    string ngaySinh;
    string gioiTinh;
    string ngayChuyenDi;

public:
    NhanVienDaChuyen();
    NhanVienDaChuyen(string ht, string mnv, string ns, string gt, string ncd);
    
    void hienThi() const;
    void ghiFile(ofstream& file) const;
    void docFile(ifstream& file);
    
    string getHoTen() const { return hoTen; }
    string getMaNhanVien() const { return maNhanVien; }
    string getNgaySinh() const { return ngaySinh; }
    string getGioiTinh() const { return gioiTinh; }
    string getNgayChuyenDi() const { return ngayChuyenDi; }
};

// ==================== Triển khai lớp NhanVien ====================

NhanVien::NhanVien() : hoTen(""), maNhanVien(""), ngaySinh(""), gioiTinh(""), 
                       queQuan(""), ngayVaoCongTy(""), luong(0.0) {}

NhanVien::NhanVien(string ht, string mnv, string ns, string gt, string qq, string nvct, double l)
    : hoTen(ht), maNhanVien(mnv), ngaySinh(ns), gioiTinh(gt), 
      queQuan(qq), ngayVaoCongTy(nvct), luong(l) {}

NhanVien::~NhanVien() {}

void NhanVien::ghiFile(ofstream& file) const {
    file << hoTen << endl;
    file << maNhanVien << endl;
    file << ngaySinh << endl;
    file << gioiTinh << endl;
    file << queQuan << endl;
    file << ngayVaoCongTy << endl;
    file << luong << endl;
}

void NhanVien::docFile(ifstream& file) {
    getline(file, hoTen);
    getline(file, maNhanVien);
    getline(file, ngaySinh);
    getline(file, gioiTinh);
    getline(file, queQuan);
    getline(file, ngayVaoCongTy);
    file >> luong;
    file.ignore();
}

// ==================== Triển khai lớp NhanVienVanPhong ====================

NhanVienVanPhong::NhanVienVanPhong() : NhanVien(), phong("") {}

NhanVienVanPhong::NhanVienVanPhong(string ht, string mnv, string ns, string gt, string qq,
                               string nvct, double l, string p)
    : NhanVien(ht, mnv, ns, gt, qq, nvct, l), phong(p) {}

void NhanVienVanPhong::hienThi() const {
    cout << "\n========================================" << endl;
    cout << "NHAN VIEN VAN PHONG" << endl;
    cout << "========================================" << endl;
    cout << "Ho va ten         : " << hoTen << endl;
    cout << "Ma nhan vien      : " << maNhanVien << endl;
    cout << "Ngay sinh         : " << ngaySinh << endl;
    cout << "Gioi tinh         : " << gioiTinh << endl;
    cout << "Que quan          : " << queQuan << endl;
    cout << "Ngay vao cong ty  : " << ngayVaoCongTy << endl;
    cout << "Luong             : " << fixed << setprecision(2) << luong << " VND" << endl;
    cout << "Phong ban         : " << phong << endl;
    cout << "========================================\n" << endl;
}

void NhanVienVanPhong::display() const {
    cout << setw(21) << left << hoTen << "|"
         << setw(12) << left << maNhanVien << "|"
         << setw(5) << left << gioiTinh << "|"
         << setw(12) << left << ngaySinh << "|"
         << setw(21) << left << queQuan << "|"
         << setw(13) << left << phong << "|"
         << setw(12) << left << ngayVaoCongTy << "|"
         << setw(11) << right << fixed << setprecision(0) << luong << "|\n";
}

string NhanVienVanPhong::getLoaiNhanVien() const {
    return "VanPhong";
}

void NhanVienVanPhong::ghiFile(ofstream& file) const {
    file << "VanPhong" << endl;
    NhanVien::ghiFile(file);
    file << phong << endl;
}

void NhanVienVanPhong::docFile(ifstream& file) {
    NhanVien::docFile(file);
    getline(file, phong);
}

// ==================== Triển khai lớp CongNhanSanXuat ====================

CongNhanSanXuat::CongNhanSanXuat() : NhanVien() {}

CongNhanSanXuat::CongNhanSanXuat(string ht, string mnv, string ns, string gt, string qq,
                                 string nvct, double l)
    : NhanVien(ht, mnv, ns, gt, qq, nvct, l) {}

void CongNhanSanXuat::hienThi() const {
    cout << "\n========================================" << endl;
    cout << "CONG NHAN SAN XUAT" << endl;
    cout << "========================================" << endl;
    cout << "Ho va ten         : " << hoTen << endl;
    cout << "Ma nhan vien      : " << maNhanVien << endl;
    cout << "Ngay sinh         : " << ngaySinh << endl;
    cout << "Gioi tinh         : " << gioiTinh << endl;
    cout << "Que quan          : " << queQuan << endl;
    cout << "Ngay vao cong ty  : " << ngayVaoCongTy << endl;
    cout << "Luong             : " << fixed << setprecision(2) << luong << " VND" << endl;
    cout << "========================================\n" << endl;
}

void CongNhanSanXuat::display() const {
    cout << setw(21) << left << hoTen << "|"
         << setw(12) << left << maNhanVien << "|"
         << setw(5) << left << gioiTinh << "|"
         << setw(12) << left << ngaySinh << "|"
         << setw(21) << left << queQuan << "|"
         << setw(12) << left << ngayVaoCongTy << "|"
         << setw(11) << right << fixed << setprecision(0) << luong << "|\n";
}

string CongNhanSanXuat::getLoaiNhanVien() const {
    return "CongNhan";
}

void CongNhanSanXuat::ghiFile(ofstream& file) const {
    file << "CongNhan" << endl;
    NhanVien::ghiFile(file);
}

void CongNhanSanXuat::docFile(ifstream& file) {
    NhanVien::docFile(file);
}

// ==================== Triển khai lớp NhanVienDaChuyen ====================

NhanVienDaChuyen::NhanVienDaChuyen() : hoTen(""), maNhanVien(""), ngaySinh(""), 
                                   gioiTinh(""), ngayChuyenDi("") {}

NhanVienDaChuyen::NhanVienDaChuyen(string ht, string mnv, string ns, string gt, string ncd)
    : hoTen(ht), maNhanVien(mnv), ngaySinh(ns), gioiTinh(gt), ngayChuyenDi(ncd) {}

void NhanVienDaChuyen::hienThi() const {
    cout << "\n========================================" << endl;
    cout << "NHAN VIEN DA CHUYEN DI" << endl;
    cout << "========================================" << endl;
    cout << "Ho va ten        : " << hoTen << endl;
    cout << "Ma nhan vien     : " << maNhanVien << endl;
    cout << "Ngay sinh        : " << ngaySinh << endl;
    cout << "Gioi tinh        : " << gioiTinh << endl;
    cout << "Ngay chuyen di   : " << ngayChuyenDi << endl;
    cout << "========================================\n" << endl;
}

void NhanVienDaChuyen::ghiFile(ofstream& file) const {
    file << hoTen << endl;
    file << maNhanVien << endl;
    file << ngaySinh << endl;
    file << gioiTinh << endl;
    file << ngayChuyenDi << endl;
}

void NhanVienDaChuyen::docFile(ifstream& file) {
    getline(file, hoTen);
    getline(file, maNhanVien);
    getline(file, ngaySinh);
    getline(file, gioiTinh);
    getline(file, ngayChuyenDi);
}

// ==================== Khai báo lớp QuanLyCongTy ====================

// Lớp quản lý công ty
class QuanLyCongTy {
private:
    vector<NhanVien*> danhSachNhanVien;
    vector<NhanVienDaChuyen> danhSachNVChuyen;
    
    string fileNhanVien;
    string fileNVChuyen;

public:
    QuanLyCongTy();
    ~QuanLyCongTy();
    
    // Quản lý danh sách nhân viên
    void themNhanVien(NhanVien* nv);
    void xoaNhanVien(string maNV);
    void timNhanVien(string maNV);
    
    // Chuyển nhân viên
    void chuyenNhanVien(string maNV, string ngayChuyenDi);
    
    // Nhập/Xuất file
    void luuDuLieu();
    void docDuLieu();
    
    // Tìm kiếm
    NhanVien* timTheoMa(string maNV);
    vector<NhanVien*> timTheoTen(string ten);
    
    // Hiển thị dạng bảng
    void hienThiBangDanhSachBanDau();
    void hienThiBangSapXepTheoLuong();
    void hienThiBangSapXepTheoTen();
    void hienThiBangNhanVienDaChuyen();
};

// ==================== Triển khai lớp QuanLyCongTy ====================

QuanLyCongTy::QuanLyCongTy() {
    fileNhanVien = "nhanvien.txt";
    fileNVChuyen = "nhanvien_chuyen.txt";
}

QuanLyCongTy::~QuanLyCongTy() {
    // Giải phóng bộ nhớ
    for (NhanVien* emp : danhSachNhanVien) {
        delete emp;
    }
    danhSachNhanVien.clear();
}

void QuanLyCongTy::themNhanVien(NhanVien* nv) {
    if (nv != nullptr) {
        danhSachNhanVien.push_back(nv);
        cout << "Them nhan vien thanh cong!" << endl;
    }
}

void QuanLyCongTy::xoaNhanVien(string maNV) {
    for (auto it = danhSachNhanVien.begin(); it != danhSachNhanVien.end(); ++it) {
        if ((*it)->getMaNhanVien() == maNV) {
            delete *it;
            danhSachNhanVien.erase(it);
            cout << "Xoa nhan vien thanh cong!" << endl;
            return;
        }
    }
    cout << "Khong tim thay nhan vien voi ma: " << maNV << endl;
}

void QuanLyCongTy::timNhanVien(string maNV) {
    for (NhanVien* emp : danhSachNhanVien) {
        if (emp->getMaNhanVien() == maNV) {
            emp->hienThi();
            return;
        }
    }
    cout << "Khong tim thay nhan vien voi ma: " << maNV << endl;
}

void QuanLyCongTy::chuyenNhanVien(string maNV, string ngayChuyenDi) {
    for (auto it = danhSachNhanVien.begin(); it != danhSachNhanVien.end(); ++it) {
        if ((*it)->getMaNhanVien() == maNV) {
            NhanVien* emp = *it;
            
            // Tạo đối tượng nhân viên đã chuyển
            NhanVienDaChuyen formerEmp(emp->getHoTen(), emp->getMaNhanVien(), 
                                    emp->getNgaySinh(), emp->getGioiTinh(), 
                                    ngayChuyenDi);
            danhSachNVChuyen.push_back(formerEmp);
            
            // Xóa khỏi danh sách hiện tại
            delete *it;
            danhSachNhanVien.erase(it);
            
            cout << "Da chuyen nhan vien thanh cong!" << endl;
            return;
        }
    }
    cout << "Khong tim thay nhan vien voi ma: " << maNV << endl;
}

void QuanLyCongTy::luuDuLieu() {
    // Lưu danh sách nhân viên hiện tại
    ofstream fileOut(fileNhanVien);
    if (!fileOut) {
        cout << "Khong the mo file de ghi: " << fileNhanVien << endl;
        return;
    }
    
    fileOut << danhSachNhanVien.size() << endl;
    for (NhanVien* emp : danhSachNhanVien) {
        emp->ghiFile(fileOut);
    }
    fileOut.close();
    
    // Lưu danh sách nhân viên đã chuyển
    ofstream fileOut2(fileNVChuyen);
    if (!fileOut2) {
        cout << "Khong the mo file de ghi: " << fileNVChuyen << endl;
        return;
    }
    
    fileOut2 << danhSachNVChuyen.size() << endl;
    for (const NhanVienDaChuyen& emp : danhSachNVChuyen) {
        emp.ghiFile(fileOut2);
    }
    fileOut2.close();
    
    cout << "Luu du lieu thanh cong!" << endl;
}

void QuanLyCongTy::docDuLieu() {
    // Xóa dữ liệu cũ trước khi đọc mới
    for (NhanVien* emp : danhSachNhanVien) {
        delete emp;
    }
    danhSachNhanVien.clear();
    danhSachNVChuyen.clear();
    
    // Đọc danh sách nhân viên hiện tại
    ifstream fileIn(fileNhanVien);
    if (!fileIn) {
        cout << "Chua co file du lieu. Bat dau voi danh sach trong." << endl;
        return;
    }
    
    int soLuong;
    fileIn >> soLuong;
    fileIn.ignore();
    
    for (int i = 0; i < soLuong; i++) {
        string loai;
        getline(fileIn, loai);
        
        NhanVien* emp = nullptr;
        if (loai == "VanPhong") {
            emp = new NhanVienVanPhong();
        } else if (loai == "CongNhan") {
            emp = new CongNhanSanXuat();
        }
        
        if (emp != nullptr) {
            emp->docFile(fileIn);
            danhSachNhanVien.push_back(emp);
        }
    }
    fileIn.close();
    
    // Đọc danh sách nhân viên đã chuyển
    ifstream fileIn2(fileNVChuyen);
    if (!fileIn2) {
        cout << "Doc du lieu thanh cong! (" << soLuong << " nhan vien)" << endl;
        return;
    }
    
    int soLuong2;
    fileIn2 >> soLuong2;
    fileIn2.ignore();
    
    for (int i = 0; i < soLuong2; i++) {
        NhanVienDaChuyen formerEmp;
        formerEmp.docFile(fileIn2);
        danhSachNVChuyen.push_back(formerEmp);
    }
    fileIn2.close();
    
    cout << "Doc du lieu thanh cong! (" << soLuong << " nhan vien)" << endl;
}

NhanVien* QuanLyCongTy::timTheoMa(string maNV) {
    for (NhanVien* emp : danhSachNhanVien) {
        if (emp->getMaNhanVien() == maNV) {
            return emp;
        }
    }
    return nullptr;
}

vector<NhanVien*> QuanLyCongTy::timTheoTen(string ten) {
    vector<NhanVien*> ketQua;
    for (NhanVien* emp : danhSachNhanVien) {
        if (emp->getHoTen().find(ten) != string::npos) {
            ketQua.push_back(emp);
        }
    }
    return ketQua;
}

// ==================== Hiển thị dạng bảng ====================

void QuanLyCongTy::hienThiBangDanhSachBanDau() {
    vector<NhanVienVanPhong*> nvVanPhong;
    vector<CongNhanSanXuat*> congNhan;
    
    // Phân loại nhân viên - đảm bảo lấy tất cả
    for (size_t i = 0; i < danhSachNhanVien.size(); i++) {
        NhanVien* emp = danhSachNhanVien[i];
        if (emp == nullptr) continue;
        
        NhanVienVanPhong* vp = dynamic_cast<NhanVienVanPhong*>(emp);
        CongNhanSanXuat* cn = dynamic_cast<CongNhanSanXuat*>(emp);
        
        if (vp != nullptr) {
            nvVanPhong.push_back(vp);
        } else if (cn != nullptr) {
            congNhan.push_back(cn);
        }
    }
    
    int n = nvVanPhong.size();
    int m = congNhan.size();
    
    // Kiểm tra nếu không có nhân viên nào
    if (n == 0 && m == 0) {
        cout << "\nDanh sach nhan vien trong!\n" << endl;
        return;
    }

    if (n > 0) {
        cout << "                                               DANH SACH NHAN VIEN VAN PHONG\n";
        cout << " |______________________________________________________________________________________________________________________|\n";
        cout << " |STT|       Ho va ten     |Ma nhan vien|  GT |  Ngay sinh |       Que quan      |  Phong ban   |Ngay vao CT|   Luong   |\n";
        cout << " |---|---------------------|------------|-----|------------|---------------------|--------------|-----------|-----------|\n";
        
        for (int i = 0; i < n; i++) {
            cout << " |" << setw(2) << i + 1 << ".|";
            nvVanPhong[i]->display();
        }
        cout << " |___|_____________________|____________|_____|____________|_____________________|______________|___________|___________|\n";
        cout << endl << endl;
    }
    
    if (m > 0) {
        cout << "                                               DANH SACH CONG NHAN SAN XUAT\n";
        cout << " |_______________________________________________________________________________________________________|\n";
        cout << " |STT|       Ho va ten     |Ma nhan vien|  GT |  Ngay sinh |       Que quan      |Ngay vao CT|   Luong   |\n";
        cout << " |---|---------------------|------------|-----|------------|---------------------|-----------|-----------|\n";
        
        for (int j = 0; j < m; j++) {
            cout << " |" << setw(2) << j + 1 << ".|";
            congNhan[j]->display();
        }
        cout << " |___|_____________________|____________|_____|____________|_____________________|___________|___________|\n";
        cout << endl << endl;
    }
}

void QuanLyCongTy::hienThiBangSapXepTheoLuong() {
    vector<NhanVienVanPhong*> nvVanPhong;
    vector<CongNhanSanXuat*> congNhan;
    
    // Phân loại nhân viên
    for (size_t i = 0; i < danhSachNhanVien.size(); i++) {
        NhanVien* emp = danhSachNhanVien[i];
        if (emp == nullptr) continue;
        
        NhanVienVanPhong* vp = dynamic_cast<NhanVienVanPhong*>(emp);
        CongNhanSanXuat* cn = dynamic_cast<CongNhanSanXuat*>(emp);
        
        if (vp != nullptr) {
            nvVanPhong.push_back(vp);
        } else if (cn != nullptr) {
            congNhan.push_back(cn);
        }
    }
    
    int n = nvVanPhong.size();
    int m = congNhan.size();
    
    // Sắp xếp nhân viên văn phòng theo lương tăng dần
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nvVanPhong[j]->getLuong() < nvVanPhong[i]->getLuong()) {
                NhanVienVanPhong* temp = nvVanPhong[i];
                nvVanPhong[i] = nvVanPhong[j];
                nvVanPhong[j] = temp;
            }
        }
    }
    
    // Sắp xếp công nhân theo lương tăng dần
    for (int i = 0; i < m - 1; i++) {
        for (int j = i + 1; j < m; j++) {
            if (congNhan[j]->getLuong() < congNhan[i]->getLuong()) {
                CongNhanSanXuat* temp = congNhan[i];
                congNhan[i] = congNhan[j];
                congNhan[j] = temp;
            }
        }
    }

    cout << "\n                                            LUONG TANG DAN CUA NHAN VIEN VAN PHONG                                     \n";
    cout << " |______________________________________________________________________________________________________________________|\n";
    cout << " |STT|       Ho va ten     |Ma nhan vien|  GT |  Ngay sinh |       Que quan      |  Phong ban   |Ngay vao CT|   Luong   |\n";
    cout << " |---|---------------------|------------|-----|------------|---------------------|--------------|-----------|-----------|\n";
    for (int i = 0; i < n; i++) {
        cout << " |" << setw(2) << i + 1 << " |";
        nvVanPhong[i]->display();
    }
    cout << " |___|_____________________|____________|_____|____________|_____________________|______________|___________|___________|\n";
    cout << "\n\n";
    
    cout << "                                      LUONG TANG DAN CUA CONG NHAN SAN XUAT                               \n";
    cout << " |_______________________________________________________________________________________________________|\n";
    cout << " |STT|       Ho va ten     |Ma nhan vien|  GT |  Ngay sinh |       Que quan      |Ngay vao CT|   Luong   |\n";
    cout << " |---|---------------------|------------|-----|------------|---------------------|-----------|-----------|\n";
    for (int i = 0; i < m; i++) {
        cout << " |" << setw(2) << i + 1 << " |";
        congNhan[i]->display();
    }
    cout << " |___|_____________________|____________|_____|____________|_____________________|____________|__________|\n";
    cout << endl;
}

void QuanLyCongTy::hienThiBangSapXepTheoTen() {
    vector<NhanVienVanPhong*> nvVanPhong;
    vector<CongNhanSanXuat*> congNhan;
    
    // Phân loại nhân viên - đảm bảo lấy tất cả
    for (size_t i = 0; i < danhSachNhanVien.size(); i++) {
        NhanVien* emp = danhSachNhanVien[i];
        if (emp == nullptr) continue;
        
        NhanVienVanPhong* vp = dynamic_cast<NhanVienVanPhong*>(emp);
        CongNhanSanXuat* cn = dynamic_cast<CongNhanSanXuat*>(emp);
        
        if (vp != nullptr) {
            nvVanPhong.push_back(vp);
        } else if (cn != nullptr) {
            congNhan.push_back(cn);
        }
    }
    
    int n = nvVanPhong.size();
    int m = congNhan.size();
    
    // Sắp xếp nhân viên văn phòng theo tên tăng dần
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nvVanPhong[j]->getHoTen() < nvVanPhong[i]->getHoTen()) {
                NhanVienVanPhong* temp = nvVanPhong[i];
                nvVanPhong[i] = nvVanPhong[j];
                nvVanPhong[j] = temp;
            }
        }
    }
    
    // Sắp xếp công nhân theo tên tăng dần
    for (int i = 0; i < m - 1; i++) {
        for (int j = i + 1; j < m; j++) {
            if (congNhan[j]->getHoTen() < congNhan[i]->getHoTen()) {
                CongNhanSanXuat* temp = congNhan[i];
                congNhan[i] = congNhan[j];
                congNhan[j] = temp;
            }
        }
    }
    
    cout << "                                          TEN TANG DAN CUA NHAN VIEN VAN PHONG                                           \n";
    cout << " |______________________________________________________________________________________________________________________|\n";
    cout << " |STT|       Ho va ten     |Ma nhan vien|  GT |  Ngay sinh |       Que quan      |  Phong ban   |Ngay vao CT|   Luong   |\n";
    cout << " |---|---------------------|------------|-----|------------|---------------------|--------------|-----------|-----------|\n";
    for (int i = 0; i < n; i++) {
        cout << " |" << setw(2) << i + 1 << " |";
        nvVanPhong[i]->display();
    }
    cout << " |___|_____________________|____________|_____|____________|_____________________|______________|___________|___________|\n";
    cout << "\n\n";
    
    cout << "                                        TEN TANG DAN CUA CONG NHAN SAN XUAT                               \n";
    cout << " |_______________________________________________________________________________________________________|\n";
    cout << " |STT|       Ho va ten     |Ma nhan vien|  GT |  Ngay sinh |       Que quan      |Ngay vao CT|   Luong   |\n";
    cout << " |---|---------------------|------------|-----|------------|---------------------|-----------|-----------|\n";
    for (int i = 0; i < m; i++) {
        cout << " |" << setw(2) << i + 1 << " |";
        congNhan[i]->display();
    }
    cout << " |___|_____________________|____________|_____|____________|_____________________|___________|___________|\n";
    cout << endl;
}

void QuanLyCongTy::hienThiBangNhanVienDaChuyen() {
    if (danhSachNVChuyen.empty()) {
        cout << "\nKhong co nhan vien nao da chuyen di!" << endl;
        return;
    }
    
    cout << "                           DANH SACH NHAN VIEN DA CHUYEN DI                                  \n";
    cout << " |__________________________________________________________________________________________|\n";
    cout << " |STT|       Ho va ten     |Ma nhan vien|  GT |  Ngay sinh |         Ngay chuyen di         |\n";
    cout << " |---|---------------------|------------|-----|------------|--------------------------------|\n";
    
    int dem = 0;
    for (const NhanVienDaChuyen& emp : danhSachNVChuyen) {
        cout << " |" << setw(2) << ++dem << ".|"
             << setw(21) << left << emp.getHoTen() << "|"
             << setw(12) << left << emp.getMaNhanVien() << "|"
             << setw(5) << left << emp.getGioiTinh() << "|"
             << setw(12) << left << emp.getNgaySinh() << "|"
             << setw(32) << left << emp.getNgayChuyenDi() << "|\n";
    }
    cout << " |___|_____________________|____________|_____|____________|________________________________|\n";
    cout << endl;
}

// ==================== Các hàm hỗ trợ ====================

void hienThiMenu() {
    cout << "\n";
    cout << "========================================" << endl;
    cout << "   HE THONG QUAN LY NHAN SU  " << endl;
    cout << "========================================" << endl;
    cout << "1.  Them nhan vien van phong" << endl;
    cout << "2.  Them cong nhan san xuat" << endl;
    cout << "3.  Tim nhan vien theo ma" << endl;
    cout << "4.  Tim nhan vien theo ten" << endl;
    cout << "5.  Xoa nhan vien" << endl;
    cout << "6.  Chuyen nhan vien di" << endl;
    cout << "7.  Hien thi bang danh sach nhan vien" << endl;
    cout << "8.  Hien thi bang sap xep theo luong" << endl;
    cout << "9.  Hien thi bang sap xep theo ten" << endl;
    cout << "10. Hien thi bang nhan vien da chuyen" << endl;
    cout << "11. Luu du lieu" << endl;
    cout << "12. Doc du lieu tu file" << endl;
    cout << "0.  Thoat chuong trinh" << endl;
    cout << "========================================" << endl;
    cout << "Nhap lua chon: ";
}

void themNhanVienVanPhong(QuanLyCongTy& qlct) {
    string hoTen, maNV, ngaySinh, gioiTinh, queQuan, ngayVaoCongTy, phong;
    double luong;
    
    cin.ignore();
    cout << "\n--- THEM NHAN VIEN VAN PHONG ---" << endl;
    cout << "Ho va ten: ";
    getline(cin, hoTen);
    cout << "Ma nhan vien: ";
    getline(cin, maNV);
    cout << "Ngay sinh (DD/MM/YYYY): ";
    getline(cin, ngaySinh);
    cout << "Gioi tinh (Nam/Nu): ";
    getline(cin, gioiTinh);
    cout << "Que quan: ";
    getline(cin, queQuan);
    cout << "Ngay vao cong ty (DD/MM/YYYY): ";
    getline(cin, ngayVaoCongTy);
    cout << "Luong: ";
    cin >> luong;
    cin.ignore();
    cout << "Phong ban: ";
    getline(cin, phong);
    
    NhanVien* emp = new NhanVienVanPhong(hoTen, maNV, ngaySinh, gioiTinh, queQuan, ngayVaoCongTy, luong, phong);
    qlct.themNhanVien(emp);
}

void themCongNhanSanXuat(QuanLyCongTy& qlct) {
    string hoTen, maNV, ngaySinh, gioiTinh, queQuan, ngayVaoCongTy;
    double luong;
    
    cin.ignore();
    cout << "\n--- THEM CONG NHAN SAN XUAT ---" << endl;
    cout << "Ho va ten: ";
    getline(cin, hoTen);
    cout << "Ma nhan vien: ";
    getline(cin, maNV);
    cout << "Ngay sinh (DD/MM/YYYY): ";
    getline(cin, ngaySinh);
    cout << "Gioi tinh (Nam/Nu): ";
    getline(cin, gioiTinh);
    cout << "Que quan: ";
    getline(cin, queQuan);
    cout << "Ngay vao cong ty (DD/MM/YYYY): ";
    getline(cin, ngayVaoCongTy);
    cout << "Luong: ";
    cin >> luong;
    cin.ignore();
    
    NhanVien* emp = new CongNhanSanXuat(hoTen, maNV, ngaySinh, gioiTinh, queQuan, ngayVaoCongTy, luong);
    qlct.themNhanVien(emp);
}

void timNhanVienTheoMa(QuanLyCongTy& qlct) {
    string maNV;
    cin.ignore();
    cout << "\nNhap ma nhan vien can tim: ";
    getline(cin, maNV);
    qlct.timNhanVien(maNV);
}

void timNhanVienTheoTen(QuanLyCongTy& qlct) {
    string ten;
    cin.ignore();
    cout << "\nNhap ten can tim: ";
    getline(cin, ten);
    
    vector<NhanVien*> ketQua = qlct.timTheoTen(ten);
    if (ketQua.empty()) {
        cout << "Khong tim thay nhan vien nao!" << endl;
    } else {
        cout << "\nTim thay " << ketQua.size() << " ket qua:" << endl;
        for (NhanVien* emp : ketQua) {
            emp->hienThi();
        }
    }
}

void xoaNhanVien(QuanLyCongTy& qlct) {
    string maNV;
    cin.ignore();
    cout << "\nNhap ma nhan vien can xoa: ";
    getline(cin, maNV);
    qlct.xoaNhanVien(maNV);
}

void chuyenNhanVien(QuanLyCongTy& qlct) {
    string maNV, ngayChuyenDi;
    cin.ignore();
    cout << "\nNhap ma nhan vien can chuyen: ";
    getline(cin, maNV);
    cout << "Nhap ngay chuyen di (DD/MM/YYYY): ";
    getline(cin, ngayChuyenDi);
    qlct.chuyenNhanVien(maNV, ngayChuyenDi);
}

// ==================== Hàm main ====================

int main() {
    QuanLyCongTy qlct;
    int luaChon;
    
    // Tự động đọc dữ liệu khi khởi động
    qlct.docDuLieu();
    
    do {
        hienThiMenu();
        cin >> luaChon;
        
        switch (luaChon) {
            case 1:
                themNhanVienVanPhong(qlct);
                break;
                
            case 2:
                themCongNhanSanXuat(qlct);
                break;
                
            case 3:
                timNhanVienTheoMa(qlct);
                break;
                
            case 4:
                timNhanVienTheoTen(qlct);
                break;
                
            case 5:
                xoaNhanVien(qlct);
                break;
                
            case 6:
                chuyenNhanVien(qlct);
                break;
                
            case 7:
                qlct.hienThiBangDanhSachBanDau();
                break;
                
            case 8:
                qlct.hienThiBangSapXepTheoLuong();
                break;
                
            case 9:
                qlct.hienThiBangSapXepTheoTen();
                break;
                
            case 10:
                qlct.hienThiBangNhanVienDaChuyen();
                break;
                
            case 11:
                qlct.luuDuLieu();
                break;
                
            case 12:
                qlct.docDuLieu();
                break;
                
            case 0:
                cout << "\nBan co muon luu du lieu truoc khi thoat? (Y/N): ";
                char choice;
                cin >> choice;
                if (choice == 'Y' || choice == 'y') {
                    qlct.luuDuLieu();
                }
                cout << "Luu du lieu thanh cong!" << endl;
                break;
                
            default:
                cout << "\nLua chon khong hop le!" << endl;
                break;
        }
        
    } while (luaChon != 0);
    
    return 0;
}

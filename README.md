## Cấu trúc dự án

```
.
├── main.cpp               # File chính chứa menu và logic điều khiển
├── nhanvien.txt           # File lưu trữ dữ liệu nhân viên hiện tại
├── nhanvien_chuyen.txt    # File lưu trữ dữ liệu nhân viên đã chuyển đi
└── README.md              # File hướng dẫn
```

## Thiết kế lớp và Chức năng Thuộc tính

### 1. NhanVien (Lớp cơ sở trừu tượng)
Lớp cơ sở chứa thông tin chung của tất cả nhân viên trong công ty.

- **Thuộc tính (protected - chỉ lớp con mới truy cập được):**
  - `hoTen` (string): Họ và tên đầy đủ của nhân viên. Ví dụ: "Nguyen Van An"
  - `maNhanVien` (string): Mã số nhân viên duy nhất, dùng để định danh và tìm kiếm. Ví dụ: "NV001"
  - `ngaySinh` (string): Ngày sinh của nhân viên theo định dạng DD/MM/YYYY. Ví dụ: "15/03/1990"
  - `gioiTinh` (string): Giới tính của nhân viên, chỉ nhận giá trị "Nam" hoặc "Nu"
  - `queQuan` (string): Quê quán, nơi sinh của nhân viên. Ví dụ: "Ha Noi", "TP Ho Chi Minh"
  - `ngayVaoCongTy` (string): Ngày nhân viên bắt đầu làm việc tại công ty, định dạng DD/MM/YYYY. Ví dụ: "01/01/2020"
  - `luong` (double): Mức lương cơ bản của nhân viên, tính bằng VND. Ví dụ: 15000000 (15 triệu)

- **Phương thức ảo thuần túy:**
  - `virtual void hienThi() const = 0`: Hiển thị thông tin chi tiết của nhân viên ra màn hình
  - `virtual string getLoaiNhanVien() const = 0`: Trả về loại nhân viên ("VanPhong" hoặc "CongNhan")

- **Đặc điểm:** 
  - Lớp cơ sở trừu tượng (Abstract Base Class) - không thể tạo đối tượng trực tiếp
  - Có destructor ảo (`virtual ~NhanVien()`) để đảm bảo giải phóng bộ nhớ đúng khi dùng con trỏ lớp cơ sở

### 2. NhanVienVanPhong (Nhân viên văn phòng)
Lớp kế thừa từ `NhanVien`, đại diện cho nhân viên làm việc tại văn phòng.

- **Kế thừa:** `public NhanVien` - kế thừa tất cả thuộc tính và phương thức từ lớp cha

- **Thuộc tính riêng (private):**
  - `phong` (string): Tên phòng ban mà nhân viên thuộc về. Ví dụ: "Phong Hanh Chinh", "Phong Ke Toan", "Phong Nhan Su"

### 3. CongNhanSanXuat (Công nhân sản xuất)
Lớp kế thừa từ `NhanVien`, đại diện cho công nhân làm việc trong nhà máy/sản xuất.

- **Kế thừa:** `public NhanVien` - kế thừa tất cả thuộc tính và phương thức từ lớp cha

- **Thuộc tính riêng:**
  - Không có thuộc tính riêng (đã được đơn giản hóa so với phiên bản ban đầu)

### 4. NhanVienDaChuyen (Nhân viên đã chuyển đi)
Lớp độc lập, không kế thừa từ `NhanVien`, lưu trữ thông tin của nhân viên đã rời khỏi công ty.

- **Thuộc tính (private):**
  - `hoTen` (string): Họ và tên của nhân viên đã chuyển đi
  - `maNhanVien` (string): Mã nhân viên (giữ nguyên để tra cứu lịch sử)
  - `ngaySinh` (string): Ngày sinh của nhân viên
  - `gioiTinh` (string): Giới tính ("Nam" hoặc "Nu")
  - `ngayChuyenDi` (string): Ngày nhân viên chính thức rời khỏi công ty, định dạng DD/MM/YYYY. Ví dụ: "05/12/2024"

- **Mục đích:** Lưu trữ lịch sử nhân viên đã từng làm việc tại công ty để tham khảo sau này

### 5. QuanLyCongTy (Lớp quản lý công ty)
Lớp quản lý toàn bộ hệ thống nhân sự của công ty.

- **Thuộc tính (private):**
  - `danhSachNhanVien` (vector<NhanVien*>): Danh sách con trỏ đến các nhân viên hiện đang làm việc tại công ty. 
    - Lưu trữ dưới dạng con trỏ để hỗ trợ đa hình (polymorphism)
    - Có thể chứa cả `NhanVienVanPhong*` và `CongNhanSanXuat*`
    - Được quản lý động, có thể thêm/xóa nhân viên
  
  - `danhSachNVChuyen` (vector<NhanVienDaChuyen>): Danh sách các nhân viên đã chuyển đi khỏi công ty.
    - Lưu trữ đối tượng trực tiếp (không phải con trỏ) vì không cần đa hình
    - Chỉ để lưu trữ lịch sử, không thay đổi sau khi thêm vào
  
  - `fileNhanVien` (string): Đường dẫn đến file lưu trữ dữ liệu nhân viên hiện tại. Mặc định: "nhanvien.txt"
    - File này lưu trữ thông tin của tất cả nhân viên đang làm việc
    - Được đọc khi khởi động chương trình và ghi khi lưu dữ liệu
  
  - `fileNVChuyen` (string): Đường dẫn đến file lưu trữ dữ liệu nhân viên đã chuyển đi. Mặc định: "nhanvien_chuyen.txt"
    - File này lưu trữ lịch sử nhân viên đã rời khỏi công ty
    - Được đọc khi khởi động và ghi khi có nhân viên mới chuyển đi

- **Chức năng chính:**
  - Thêm/Xóa/Tìm kiếm nhân viên
  - Chuyển nhân viên đi (từ danh sách hiện tại sang danh sách đã chuyển)
  - Hiển thị danh sách dạng bảng (ban đầu, sắp xếp theo lương, sắp xếp theo tên)
  - Lưu/Đọc dữ liệu từ file để lưu trữ lâu dài

## Sơ đồ kế thừa (UML)

```
                    ┌─────────────────┐
                    │   NhanVien      │ (Abstract)
                    │─────────────────│
                    │ - hoTen         │ (họ tên)
                    │ - maNhanVien    │ (mã NV)
                    │ - ngaySinh      │ (ngày sinh)
                    │ - gioiTinh      │ (giới tính)
                    │ - queQuan       │ (quê quán)
                    │ - ngayVaoCongTy │ (ngày vào CT)
                    │ - luong         │ (lương)
                    │─────────────────│
                    │ + hienThi() = 0 │ (Pure Virtual)
                    │ + getLoaiNV() = 0│
                    │ + ~NhanVien()   │ (Virtual Destructor)
                    └─────────────────┘
                            △
                            │
                ┌───────────┴───────────┐
                │                       │
    ┌───────────────────┐   ┌───────────────────┐
    │ NhanVienVanPhong  │   │ CongNhanSanXuat   │
    │───────────────────│   │───────────────────│
    │ - phong           │   │ (không có thuộc   │
    │   (phòng ban)     │   │  tính riêng)      │
    │───────────────────│   │───────────────────│
    │ + hienThi()       │   │ + hienThi()       │
    │ + getLoaiNV()     │   │ + getLoaiNV()     │
    └───────────────────┘   └───────────────────┘

    ┌───────────────────┐
    │ NhanVienDaChuyen │ (Independent)
    │───────────────────│
    │ - hoTen           │ (họ tên)
    │ - maNhanVien      │ (mã NV)
    │ - ngaySinh        │ (ngày sinh)
    │ - gioiTinh        │ (giới tính)
    │ - ngayChuyenDi    │ (ngày chuyển đi)
    └───────────────────┘

    ┌───────────────────────────┐
    │ QuanLyCongTy              │
    │───────────────────────────│
    │ - danhSachNhanVien        │ (vector<NhanVien*>)
    │ - danhSachNVChuyen        │ (vector<NhanVienDaChuyen>)
    │ - fileNhanVien            │ (đường dẫn file)
    │ - fileNVChuyen            │ (đường dẫn file)
    │───────────────────────────│
    │ + themNhanVien()          │
    │ + xoaNhanVien()           │
    │ + timNhanVien()           │
    │ + chuyenNhanVien()        │
    │ + hienThiBang...()        │
    │ + luuDuLieu()             │
    │ + docDuLieu()             │
    │ + ~QuanLyCongTy()         │ (destructor)
    └───────────────────────────┘
```

## Menu và Chức năng

Hệ thống cung cấp menu với các chức năng sau:

1. **Them nhan vien van phong** - Thêm nhân viên văn phòng mới vào hệ thống
2. **Them cong nhan san xuat** - Thêm công nhân sản xuất mới vào hệ thống
3. **Tim nhan vien theo ma** - Tìm kiếm nhân viên theo mã nhân viên và hiển thị thông tin
4. **Tim nhan vien theo ten** - Tìm kiếm nhân viên theo tên (tìm kiếm một phần)
5. **Xoa nhan vien** - Xóa nhân viên khỏi danh sách hiện tại
6. **Chuyen nhan vien di** - Chuyển nhân viên từ danh sách hiện tại sang danh sách đã chuyển đi
7. **Hien thi bang danh sach nhan vien** - Hiển thị danh sách nhân viên dạng bảng (phân loại theo loại)
8. **Hien thi bang sap xep theo luong** - Hiển thị danh sách nhân viên sắp xếp theo lương tăng dần
9. **Hien thi bang sap xep theo ten** - Hiển thị danh sách nhân viên sắp xếp theo tên tăng dần (A-Z)
10. **Hien thi bang nhan vien da chuyen** - Hiển thị danh sách nhân viên đã chuyển đi dạng bảng
11. **Luu du lieu** - Lưu toàn bộ dữ liệu vào file
12. **Doc du lieu tu file** - Đọc dữ liệu từ file (tự động đọc khi khởi động)
0. **Thoat chuong trinh** - Thoát chương trình (có hỏi xác nhận lưu dữ liệu)

## Cấu trúc File Dữ liệu

### File `nhanvien.txt`
- Dòng 1: Số lượng nhân viên
- Mỗi nhân viên gồm:
  - Dòng 1: Loại nhân viên ("VanPhong" hoặc "CongNhan")
  - Dòng 2-8: Thông tin cơ bản (hoTen, maNhanVien, ngaySinh, gioiTinh, queQuan, ngayVaoCongTy, luong)
  - Nếu là VanPhong: Dòng 9: phong (phòng ban)
  - Nếu là CongNhan: Không có thêm dòng

### File `nhanvien_chuyen.txt`
- Dòng 1: Số lượng nhân viên đã chuyển đi
- Mỗi nhân viên gồm 5 dòng: hoTen, maNhanVien, ngaySinh, gioiTinh, ngayChuyenDi

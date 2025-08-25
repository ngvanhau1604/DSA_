#define _CRT_SECURE_NO_WARNINGS
#include <conio.h>
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <map>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <sstream>
#include <algorithm>
#include <cstdlib> //để dùng exit(0)
#include <limits>  // để dùng numeric_limits

using namespace std;

struct tgian
{
    int phut;
    int gio;
    int ngay;
    int thang;
    int nam;
};

// Cấu trúc dữ liệu cho Máy bay
struct info_each_MayBay
{
    char soHieuMB[15]; // primary key
    char loaiMB[40];
    int soCho;
};

struct nodeMayBay
{
    int soluongMayBay = 0;
    info_each_MayBay* nodes[300];
} dsMayBay;

// Cấu trúc dữ liệu cho Vé
// kiểm tra số CMND
struct Ve
{
    int soVe;
    char soCMND[15]; // primary key
};

struct nodeVe
{
    Ve data;
    nodeVe* next = NULL;
};

// Cấu trúc dữ liệu cho Chuyến bay
struct ChuyenBay
{
    char maCB[15]; // primary key
    tgian ngayGioKhoiHanh;
    string sanBayDen;
    int trangThai; // 0: huy chuyen, 1: con ve, 2: het ve, 3: hoan tat
    char soHieuMB[15];
    nodeVe* dsVe; // danh sách liên kết đơn
};

struct nodeChuyenBay
{
    nodeChuyenBay* next = NULL;
    ChuyenBay data;
};

nodeChuyenBay* head_DanhSachChuyenBay = NULL; // dsChuyenBay là head/first của danh sách chuyến bay

// Cấu trúc dữ liệu cho Hành khách
//////////////////////
//////////////XAY DUNG HANH KHACH, DANH SACH HANH KHACH

struct HanhKhach
{
    char soCMND[15]; // primary key
    string ho;
    string ten;
    string phai;
};
struct BSTNode
{
    HanhKhach data;
    BSTNode* left = nullptr;
    BSTNode* right = nullptr;
};

BSTNode* rootHanhKhach = nullptr;

void inThongTinHanhKhach(const char* soCMND);
void hienThiDanhSachVe(string maCB);
void inDanhSachHanhKhachBST(BSTNode* node);
void xuLyLuaChon(int luaChon);

int demHanhKhach(BSTNode* node)
{
    if (node == NULL)
        return 0;
    return 1 + demHanhKhach(node->left) + demHanhKhach(node->right);
}

BSTNode* insertHanhKhach(BSTNode* root, HanhKhach hk)
{
    if (!root)
    {
        BSTNode* newNode = new BSTNode;
        newNode->data = hk;
        return newNode;
    }

    if (strcmp(hk.soCMND, root->data.soCMND) < 0)
        root->left = insertHanhKhach(root->left, hk);
    else if (strcmp(hk.soCMND, root->data.soCMND) > 0)
        root->right = insertHanhKhach(root->right, hk);
    else
        return root; // Duplicate keys are not allowed

    return root;
}
// thêm hành khách
void update_root_HanhKhach(HanhKhach hk)
{
    rootHanhKhach = insertHanhKhach(rootHanhKhach, hk);
}
HanhKhach* searchHanhKhach(BSTNode* node, const char* soCMND)
{
    if (!node)
        return nullptr;

    int tmp = strcmp(soCMND, node->data.soCMND);

    if (tmp == 0)
    {
        // Tạo một bản sao của dữ liệu hành khách
        HanhKhach* newHanhKhach = new HanhKhach;
        strcpy(newHanhKhach->soCMND, node->data.soCMND);
        newHanhKhach->ho = node->data.ho;
        newHanhKhach->ten = node->data.ten;
        newHanhKhach->phai = node->data.phai;
        return newHanhKhach;
    }

    if (tmp < 0)
        return searchHanhKhach(node->left, soCMND);

    return searchHanhKhach(node->right, soCMND);
}

// Wrapper function for searching HanhKhach
HanhKhach* timHanhKhach(const char* soCMND)
{
    return searchHanhKhach(rootHanhKhach, soCMND);
}

// tìm kiếm chuyến bay
bool searchChuyenBay(char const* maCB)
{
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {
        if (strcmp(maCB, current->data.maCB) == 0)
        {
            return true;
        }
        current = current->next;
    }
    return false;
}
// tìm kiếm số hiệu máy bay
bool searchSoHieuMB(char const* soHieuMB)
{
    for (int i = 0; i < dsMayBay.soluongMayBay; i++)
    {
        if (strcmp(soHieuMB, dsMayBay.nodes[i]->soHieuMB) == 0)
        {
            return true;
        }
    }
    return false;
}
bool searchLoaiMB(char const* loaiMB)
{
    for (int i = 0; i < dsMayBay.soluongMayBay; i++)
    {
        if (strcmp(loaiMB, dsMayBay.nodes[i]->loaiMB) == 0)
        {
            return true;
        }
    }
    return false; // Thêm return false ở cuối hàm
}
// tìm kiếm số chứng minh nhân dân
bool searchSoCMND(BSTNode* node, const char* soCMND)
{
    if (!node)
        return 0;
    if (strcmp(soCMND, node->data.soCMND) == 0)
        return 1;

    if (strcmp(soCMND, node->data.soCMND) < 0)
        return searchSoCMND(node->left, soCMND);

    return searchSoCMND(node->right, soCMND);
}
bool checkSo(string input)
{
    for (char x : input)
    {
        if (!isdigit(x))
        {
            return false;
        }
    }
    return true;
}
// Hàm kiểm tra trạng thái chuyến bay
bool kiemTraTrangThaiChuyenBay(const char* maCB)
{
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {
        if (strcmp(current->data.maCB, maCB) == 0)
        {
            // Kiểm tra trạng thái chuyến bay
            if (current->data.trangThai == 2 || current->data.trangThai == 3 || current->data.trangThai == 0)
            {
                cout << "Chuyen bay khong kha dung\n";
                system("pause");
                return false;
            }
            return true;
        }
        current = current->next;
    }
    return false;
}

// đếm số lượng hành khách
void demHanhKhach(BSTNode* node, int& count)
{
    if (node == NULL)
        return;
    demHanhKhach(node->left, count);
    count++;
    demHanhKhach(node->right, count);
}
// ghi hành khách vào file
void ghiHanhKhachVaoFile(BSTNode* node, ofstream& file)
{
    if (node == NULL)
        return;
    ghiHanhKhachVaoFile(node->left, file);
    file << node->data.soCMND << " "
        << node->data.ho << " "
        << node->data.ten << " "
        << node->data.phai << endl;
    ghiHanhKhachVaoFile(node->right, file);
}
void docDanhSachMayBay()
{
    // ifstream file("d:\\Code\\C++\\DSA\\BigAssignment\\output\\data.txt");
    ifstream file1("ds_mb.txt");
    if (file1.is_open())
    {
        dsMayBay.soluongMayBay = 0;
        while (!file1.eof())
        {
            info_each_MayBay* mb = new info_each_MayBay;
            if (file1 >> mb->soHieuMB >> mb->loaiMB >> mb->soCho)
            {
                dsMayBay.nodes[dsMayBay.soluongMayBay++] = mb;
            }
            else
            {
                delete mb;
                break;
            }
        }
        file1.close();
    }
}
bool thoat = false;

// Hàm tạo file danh sách vé cho chuyến bay
void taoFileDanhSachVe(const char* maCB, int soCho)
{
    string filename = "danh sách vé/" + string(maCB) + ".txt";
    ofstream file(filename);
    if (file.is_open())
    {
        int count = 0;
        for (int i = 1; i <= soCho; i++)
        {
            file << "[" << i << "] Available";
            count++;
            if (count == 5)
            {
                file << endl;
                count = 0;
            }
            else if (i != soCho)
            {
                file << "    ";
            }
        }
        if (count != 0)
            file << endl;
        file << "CMND:" << endl; // Dòng cuối để lưu CMND
        file.close();
    }
}

void docDanhSachChuyenBay()
{
    ifstream file2("ds_cb.txt");
    if (file2.is_open())
    {
        // đọc file, tạo danh sách chuyến bay dựa vào file
        // tạo danh sách vé dựa vào số chỗ ngồi của máy bay
        // tạo các file danh sách vé dựa vào mã chuyến bay
        // KHÔNG cần xóa danh sách cũ vì chỉ đọc file 1 lần khi khởi động
        nodeChuyenBay* tmp = NULL;
        string line;
        while (getline(file2, line))
        {
            if (line.empty())
                continue;
            // tách các phần tử dựa trên khoảng trống
            stringstream ss(line);
            nodeChuyenBay* newNode = new nodeChuyenBay;
            // Đọc thông tin chuyến bay
            if (ss >> newNode->data.maCB >> newNode->data.ngayGioKhoiHanh.ngay >> newNode->data.ngayGioKhoiHanh.thang >> newNode->data.ngayGioKhoiHanh.nam >> newNode->data.ngayGioKhoiHanh.gio >> newNode->data.ngayGioKhoiHanh.phut >> newNode->data.sanBayDen >> newNode->data.trangThai >> newNode->data.soHieuMB)
            {
                // Khởi tạo danh sách vé
                newNode->data.dsVe = NULL;
                // Tìm số chỗ ngồi của máy bay
                int soCho = 0;
                for (int i = 0; i < dsMayBay.soluongMayBay; ++i)
                {
                    if (strcmp(dsMayBay.nodes[i]->soHieuMB, newNode->data.soHieuMB) == 0)
                    {
                        soCho = dsMayBay.nodes[i]->soCho;
                        break;
                    }
                }
                // Tạo file danh sách vé
                taoFileDanhSachVe(newNode->data.maCB, soCho);
                // Tạo danh sách vé dựa trên số chỗ ngồi
                for (int i = 1; i <= soCho; i++)
                {
                    nodeVe* newVe = new nodeVe;
                    newVe->data.soVe = i;
                    newVe->data.soCMND[0] = '\0'; // Khởi tạo CMND rỗng
                    // thêm vé vào đầu danh sách vé
                    newVe->next = newNode->data.dsVe;
                    // cập nhật head của danh sách vé
                    newNode->data.dsVe = newVe;
                }

                // Thêm vào cuối danh sách
                if (tmp == NULL)
                {
                    head_DanhSachChuyenBay = newNode;
                }
                else
                {
                    tmp->next = newNode;
                }
                tmp = newNode;
            }
            else
            {
                cout << "Warning: Invalid data format in line: " << line << endl;
                delete newNode;
            }
        }
        file2.close();
    }
    else
    {
        cout << "Khong the mo file ds_cb.txt!" << endl;
    }
}
void docDanhSachHanhKhach()
{
    ifstream file3("ds_hk.txt");
    if (file3.is_open())
    {
        // chèn thông tin từ file vô cây BST
        string line;
        while (getline(file3, line))
        {
            HanhKhach hk;
            stringstream ss(line);
            string tu;
            ss >> hk.soCMND; // từ đầu tiên
            ss >> hk.ho;     // từ thứ hai

            hk.ten = "";
            while (ss >> tu)
            {
                if (tu == "Nam" || tu == "Nu")
                {
                    // lưu phái
                    hk.phai = tu;
                    break;
                }
                // lưu tên
                if (!hk.ten.empty())
                    hk.ten += " ";
                hk.ten += tu;
            }

            update_root_HanhKhach(hk);
        }
        file3.close();
    }
}

// Hàm thêm máy bay
void themMayBay(info_each_MayBay* mb)
{
    // Thêm vào cấu trúc dữ liệu
    dsMayBay.nodes[dsMayBay.soluongMayBay++] = mb;

    // Thêm vào file
    ofstream file("ds_mb.txt", ios::app); // append ghi vào cuối file
    if (file.is_open())
    {
        file << endl
            << mb->soHieuMB << " " << mb->loaiMB << " " << mb->soCho;
        file.close();
    }
}

// Hàm xóa máy bay
void xoaMayBay(const char* soHieuMB)
{
    // Xóa khỏi cấu trúc dữ liệu
    for (int i = 0; i < dsMayBay.soluongMayBay; ++i)
    {
        if (strcmp(dsMayBay.nodes[i]->soHieuMB, soHieuMB) == 0)
        {
            delete dsMayBay.nodes[i];
            for (int j = i; j < dsMayBay.soluongMayBay - 1; ++j)
            {
                dsMayBay.nodes[j] = dsMayBay.nodes[j + 1];
            }
            dsMayBay.soluongMayBay--;
            break;
        }
    }

    // Xóa khỏi file
    ifstream fileIn("ds_mb.txt");
    ofstream fileOut("temp.txt");
    string line;
    bool found = false;

    if (fileIn.is_open() && fileOut.is_open())
    {
        while (getline(fileIn, line))
        {
            stringstream ss(line);
            string currentSoHieu;
            ss >> currentSoHieu;
            if (currentSoHieu != soHieuMB)
            {
                fileOut << line << endl;
            }
            else
            {
                found = true;
            }
        }
        fileIn.close();
        fileOut.close();

        // Xóa file cũ và đổi tên file tạm
        remove("ds_mb.txt");
        rename("temp.txt", "ds_mb.txt");
    }

    // Cập nhật lại danh sách máy bay từ file
    docDanhSachMayBay();
}

// Hàm hiệu chỉnh máy bay
void hieuChinhMayBay(const char* soHieuMB, const char* loaiMB, int soCho)
{
    // Cập nhật trong cấu trúc dữ liệu
    for (int i = 0; i < dsMayBay.soluongMayBay; ++i)
    {
        if (strcmp(dsMayBay.nodes[i]->soHieuMB, soHieuMB) == 0)
        {
            strcpy(dsMayBay.nodes[i]->loaiMB, loaiMB);
            dsMayBay.nodes[i]->soCho = soCho;
            break;
        }
    }

    // Cập nhật trong file
    ifstream fileIn("ds_mb.txt");
    ofstream fileOut("temp.txt");
    string line;

    if (fileIn.is_open() && fileOut.is_open())
    {
        while (getline(fileIn, line))
        {
            stringstream ss(line);
            string currentSoHieu;
            ss >> currentSoHieu;

            if (currentSoHieu == soHieuMB)
            {
                // Ghi thông tin mới
                fileOut << soHieuMB << " " << loaiMB << " " << soCho << endl;
            }
            else
            {
                // Giữ nguyên dòng cũ
                fileOut << line << endl;
            }
        }
        fileIn.close();
        fileOut.close();

        // Xóa file cũ và đổi tên file tạm
        remove("ds_mb.txt");
        rename("temp.txt", "ds_mb.txt");
    }

    // Cập nhật lại danh sách máy bay từ file
    docDanhSachMayBay();
}
void LuuDanhSachChuyenBay()
{
    ofstream file("ds_cb.txt");
    if (file.is_open())
    {
        // Đếm số lượng chuyến bay
        int soLuongChuyenBay = 0;
        nodeChuyenBay* current = head_DanhSachChuyenBay;
        while (current != NULL)
        {
            soLuongChuyenBay++;
            current = current->next;
        }

        // Ghi số lượng chuyến bay
        file << soLuongChuyenBay << endl;

        // Ghi thông tin từng chuyến bay
        current = head_DanhSachChuyenBay;
        while (current != NULL)
        {
            file << current->data.maCB << " "
                << current->data.ngayGioKhoiHanh.ngay << " "
                << current->data.ngayGioKhoiHanh.thang << " "
                << current->data.ngayGioKhoiHanh.nam << " "
                << current->data.ngayGioKhoiHanh.gio << " "
                << current->data.ngayGioKhoiHanh.phut << " "
                << current->data.sanBayDen << " "
                << current->data.trangThai << " "
                << current->data.soHieuMB << endl;

            current = current->next;
        }
        file.close();
    }
}
// Hàm thêm chuyến bay
void themChuyenBay(ChuyenBay cb)
{
    // Kiểm tra số hiệu máy bay có tồn tại không
    bool found = false;
    int soCho = 0;
    for (int i = 0; i < dsMayBay.soluongMayBay; ++i)
    {
        if (strcmp(dsMayBay.nodes[i]->soHieuMB, cb.soHieuMB) == 0)
        {
            found = true;
            soCho = dsMayBay.nodes[i]->soCho;
            break;
        }
    }
    if (!found)
    {
        cout << "So hieu may bay khong ton tai!" << endl;
        return;
    }

    // Kiểm tra máy bay có bị bận không (cùng ngày)
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {
        if (
            strcmp(cb.soHieuMB, current->data.soHieuMB) == 0 &&
            current->data.ngayGioKhoiHanh.nam == cb.ngayGioKhoiHanh.nam &&
            current->data.ngayGioKhoiHanh.thang == cb.ngayGioKhoiHanh.thang &&
            current->data.ngayGioKhoiHanh.ngay == cb.ngayGioKhoiHanh.ngay)
        {
            cout << "May bay da co chuyen bay khac trong ngay nay, may bay ban!" << endl;
			system("pause");
            return;
        }
        current = current->next;
    }

    // Kiểm tra mã chuyến bay đã tồn tại chưa
    current = head_DanhSachChuyenBay;
    while (current != NULL)
    {
        if (strcmp(cb.maCB, current->data.maCB) == 0)
        {
            cout << "Da ton tai chuyen bay voi ma CB nay!" << endl;
            return;
        }
        current = current->next;
    }

    // Tạo node mới cho chuyến bay
    nodeChuyenBay* newNode = new nodeChuyenBay;
    newNode->data = cb;
    newNode->data.dsVe = NULL; // Khởi tạo danh sách vé rỗng

    // Tạo file danh sách vé
    taoFileDanhSachVe(cb.maCB, soCho);

    // Khởi tạo danh sách vé dựa trên số chỗ ngồi của máy bay
    for (int i = 1; i <= soCho; i++)
    {
        nodeVe* newVe = new nodeVe;
        newVe->data.soVe = i;
        newVe->data.soCMND[0] = '\0'; // Khởi tạo CMND rỗng
        newVe->next = newNode->data.dsVe;
        newNode->data.dsVe = newVe;
    }

    // Thêm vào danh sách liên kết theo thứ tự mã chuyến bay
    nodeChuyenBay* prev = nullptr;
    nodeChuyenBay* curr = head_DanhSachChuyenBay;
    while (curr != nullptr && strcmp(cb.maCB, curr->data.maCB) > 0)
    {
        prev = curr;
        curr = curr->next;
    }
    if (prev == nullptr)
    {
        newNode->next = head_DanhSachChuyenBay;
        head_DanhSachChuyenBay = newNode;
    }
    else
    {
        prev->next = newNode;
        newNode->next = curr;
    }

    cout << "Da them chuyen bay thanh cong voi " << soCho << " ve!" << endl;

    // Lưu lại toàn bộ danh sách chuyến bay ra file
    LuuDanhSachChuyenBay();
}

// Hàm hiệu chỉnh ngày giờ khởi hành của chuyến bay
bool hieuChinhChuyenBay(const char* maCB)
{
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    if (current == NULL)
    {
        cout << "Danh sach chuyen bay rong !\n";
        return false;
    }
    while (current != NULL)
    {
        if (strcmp(current->data.maCB, maCB) == 0)
        {
            ChuyenBay cb;
            while (true)
            {
                cout << "Nhap ngay gio khoi hanh moi(ngay thang nam gio phut): ";
                string ngay, thang, nam, gio, phut;
                cin >> ngay >> thang >> nam >> gio >> phut;

                // Kiểm tra định dạng số
                if (!checkSo(ngay) || !checkSo(thang) || !checkSo(nam) || !checkSo(gio) || !checkSo(phut))
                {
                    cout << "Ngay gio khoi hanh khong hop le, vui long nhap lai\n";
                    continue;
                }

                int ngayInt = stoi(ngay);
                int thangInt = stoi(thang);
                int namInt = stoi(nam);
                int gioInt = stoi(gio);
                int phutInt = stoi(phut);

                // Khởi tạo các cờ
                bool FlagNgay = true;
                bool FlagThang = true;
                bool FlagNam = true;
                bool FlagGio = true;
                bool FlagPhut = true;
                bool coLoi = false;

                // Kiểm tra ngày
                if (ngayInt < 1 || ngayInt > 31)
                {
                    cout << "Ngay khong hop le! Ngay phai tu 1 den 31\n";
                    FlagNgay = false;
                }

                // Kiểm tra tháng
                if (thangInt < 1 || thangInt > 12)
                {
                    cout << "Thang khong hop le! Thang phai tu 1 den 12\n";
                    FlagThang = false;
                }

                // Kiểm tra năm
                if (namInt < 2025)
                {
                    cout << "Nam khong hop le! Nam phai tu 2025 tro len\n";
                    FlagNam = false;
                }

                // Kiểm tra giờ
                if (gioInt < 0 || gioInt > 23)

                {
                    cout << "Gio khong hop le! Gio phai tu 0 den 23\n";
                    FlagGio = false;
                }

                // Kiểm tra phút
                if (phutInt < 0 || phutInt > 59)
                {
                    cout << "Phut khong hop le! Phut phai tu 0 den 59\n";
                    FlagPhut = false;
                }
                if (!FlagNgay || !FlagThang || !FlagNam || !FlagGio || !FlagPhut)
                    continue;

                // Nếu tất cả đều hợp lệ, lưu vào cb
                cb.ngayGioKhoiHanh.ngay = ngayInt;
                cb.ngayGioKhoiHanh.thang = thangInt;
                cb.ngayGioKhoiHanh.nam = namInt;
                cb.ngayGioKhoiHanh.gio = gioInt;
                cb.ngayGioKhoiHanh.phut = phutInt;
                break;
            }
            current->data.ngayGioKhoiHanh = cb.ngayGioKhoiHanh;
            cout << "Da hieu chinh ngay gio khoi hanh thanh cong!" << endl;
            return true;
        }
        current = current->next;
    }
    cout << "Khong ton tai chuyen bay, vui long kiem tra lai ma chuyen bay\n";
    return false;
}
// Hàm xóa file danh sách vé
void xoaFileDanhSachVe(const char* maCB)
{
    string filename = "danh sách vé/" + string(maCB) + ".txt";
    remove(filename.c_str());
}
// Hàm hủy chuyến bay
void huyChuyenBay(const char* maCB)
{
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {
        if (strcmp(current->data.maCB, maCB) == 0)
        {
            current->data.trangThai = 0;
            
			cout << "Da huy chuyen bay voi ma CB: " << maCB << endl;
            system("pause");
            return;
        }
        current = current->next;
    }
	cout << "Khong tim thay chuyen bay voi ma CB: " << maCB << endl;
	system("pause");
}

// Hàm đặt vé dựa trên mã chuyến bay
void capNhatTrangThaiVe(const char* maCB, int soVe, const char* soCMND, bool datVe)
{
    string filename = "danh sách vé/" + string(maCB) + ".txt";
    ifstream fileIn(filename);
    vector<string> lines;
    string line;
    bool found = false;

    while (getline(fileIn, line))
    {
        if (line.find("CMND:") != string::npos)
        {
            lines.push_back(line);
            break;
        }
        stringstream ss(line);
        string ve;
        while (ss >> ve)
        {
            if (ve.find("[" + to_string(soVe) + "]") != string::npos)
            {
                if (datVe)
                {
                    ve = "[" + to_string(soVe) + "] Unavailable";
                }
                else
                {
                    ve = "[" + to_string(soVe) + "] Available";
                }
                found = true;
            }
            lines.push_back(ve);
        }
    }

    // Đọc các CMND
    while (getline(fileIn, line))
    {
        lines.push_back(line);
    }
    fileIn.close();

    // Ghi lại file
    ofstream fileOut(filename);
    if (fileOut.is_open())
    {
        for (const string& l : lines)
        {
            fileOut << l << endl;
        }
        if (datVe)
        {
            fileOut << soCMND << endl;
        }
        fileOut.close();
    }
}

// Hàm kiểm tra CMND trong file danh sách vé
bool kiemTraCMNDTrongFile(const char* maCB, const char* soCMND)
{
    string filename = "danh sách vé/" + string(maCB) + ".txt";
    ifstream file(filename);
    if (file.is_open())
    {
        string line;
        while (getline(file, line))
        {
            if (line.find("CMND:") != string::npos)
            {
                string cmnd;
                while (getline(file, cmnd))
                {
                    if (cmnd == soCMND)
                    {
                        file.close();
                        return true;
                    }
                }
            }
        }
        file.close();
    }
    return false;
}
void datVe(string maCB, Ve ve)
{
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {
        if (strcmp(current->data.maCB, maCB.c_str()) == 0)
        {
            // Kiểm tra trạng thái chuyến bay
            if (current->data.trangThai == 2 || current->data.trangThai == 3 || current->data.trangThai == 0)
            {
                cout << "Chuyen bay khong kha dung\n";
                system("pause");
                return;
            }

            // Kiểm tra số CMND có tồn tại không
            if (!timHanhKhach(ve.soCMND))
            {
                cout << "So CMND khong ton tai trong he thong!" << endl;
                return;
            }

            // Kiểm tra xem hành khách đã đặt vé trên chuyến bay này chưa
            if (kiemTraCMNDTrongFile(maCB.c_str(), ve.soCMND))
            {
                cout << "Hanh khach da dat ve tren chuyen bay nay!" << endl;
                return;
            }

            // Tìm vé theo số vé
            nodeVe* vePtr = current->data.dsVe;
            while (vePtr != NULL)
            {
                if (vePtr->data.soVe == ve.soVe)
                {
                    if (strlen(vePtr->data.soCMND) != 0)
                    {
                        cout << "Ve so " << ve.soVe << " da co nguoi dat!" << endl;
                        return;
                    }
                    strcpy(vePtr->data.soCMND, ve.soCMND);
                    // Cập nhật trạng thái vé trong file
                    capNhatTrangThaiVe(maCB.c_str(), ve.soVe, ve.soCMND, true);
                    cout << "Dat ve thanh cong!" << endl;
                    return;
                }
                vePtr = vePtr->next;
            }
            cout << "So ve khong hop le!" << endl;
            return;
        }
        current = current->next;
    }
    cout << "Khong tim thay chuyen bay!" << endl;
}

void huyVe(string maCB, string soCMND)
{
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {
        if (strcmp(current->data.maCB, maCB.c_str()) == 0)
        {
            if (current->data.trangThai == 2 || current->data.trangThai == 3 || current->data.trangThai == 0)
            {
                cout << "Chuyen bay da bay hoac da bi huy!\nKhong the huy ve!" << endl;
                system("pause");
                return;
            }
            nodeVe* currentVe = current->data.dsVe;
            while (currentVe != NULL)
            {
                if (strcmp(currentVe->data.soCMND, soCMND.c_str()) == 0)
                {

                    cout << "Da tim thay ve voi so CMND: " << soCMND << endl;
                    cout << "So ve: " << currentVe->data.soVe << endl;
                    cout << "Ngay gio khoi hanh: "
                        << current->data.ngayGioKhoiHanh.gio << ":"
                        << current->data.ngayGioKhoiHanh.phut << " "
                        << current->data.ngayGioKhoiHanh.ngay << "/"
                        << current->data.ngayGioKhoiHanh.thang << "/"
                        << current->data.ngayGioKhoiHanh.nam << endl;
                    cout << "Noi den: " << current->data.sanBayDen << endl;

                    cout << "/nBan co chac chan muon huy ve nay khong? (y: huy ve | nhap ki tu bat ky khac de khong huy ve): ";
                    char choice;
                    cin >> choice;
                    if (choice != 'y' && choice != 'Y')
                    {
                        cout << "Khong tiep tuc huy ve!"
                            << endl;

                        return;
                    }

                    // Cập nhật trạng thái vé trong file
                    capNhatTrangThaiVe(maCB.c_str(), currentVe->data.soVe, soCMND.c_str(), false);
                    strcpy(currentVe->data.soCMND, ""); // Xóa CMND

                    cout << "Da huy ve thanh cong!" << endl;
                    return;
                }
                currentVe = currentVe->next;
            }
            cout << "Khong tim thay ve voi so CMND nay!" << endl;
            return;
        }
        current = current->next;
    }
    cout << "Khong tim thay chuyen bay!" << endl;
}

// Hàm hủy vé
void huyVe(string maCB, int soVe)
{
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {
        if (strcmp(current->data.maCB, maCB.c_str()) == 0)
        {
            if (current->data.trangThai == 2 || current->data.trangThai == 3 || current->data.trangThai == 0)
            {
                cout << "Chuyen bay da bay hoac da bi huy!\nKhong the huy ve!" << endl;
                system("pause");
                return;
            }
            nodeVe* currentVe = current->data.dsVe;
            while (currentVe != NULL)
            {
                if (currentVe->data.soVe == soVe)
                {
                    if (strlen(currentVe->data.soCMND) == 0)
                    {
                        cout << "Ve chua duoc dat nen khong the huy!" << endl;
                    }
                    else
                    {
                        cout << "Da tim thay ve so: " << soVe << endl;
                        cout << "So CMND: " << currentVe->data.soCMND << endl;
                        cout << "Ngay gio khoi hanh: "
                            << current->data.ngayGioKhoiHanh.gio << ":"
                            << current->data.ngayGioKhoiHanh.phut << " "
                            << current->data.ngayGioKhoiHanh.ngay << "/"
                            << current->data.ngayGioKhoiHanh.thang << "/"
                            << current->data.ngayGioKhoiHanh.nam << endl;
                        cout << "Noi den: " << current->data.sanBayDen << endl;
                        cout << "Ban co chac chan muon huy ve nay khong? (y: huy ve | nhap ki tu bat ky khac de khong huy ve): ";
                        char choice;
                        cin >> choice;
                        if (choice == 'y' || choice == 'Y')
                        {
                            // Cập nhật trạng thái vé trong file
                            capNhatTrangThaiVe(maCB.c_str(), soVe, currentVe->data.soCMND, false);
                            strcpy(currentVe->data.soCMND, ""); // Chỉ xóa thông tin CMND, không xóa node vé
                            cout << "Da huy ve thanh cong!" << endl;
                        }
                        else
                        {
                            cout << "Khong tiep tuc huy ve!" << endl;
                            return;
                        }
                    }
                    return;
                }
                currentVe = currentVe->next;
            }
            cout << "Khong tim thay so ve!" << endl;
            return;
        }
        current = current->next;
    }
    cout << "Khong tim thay chuyen bay!" << endl;
}

// Hàm in danh sách hành khách thuộc chuyến bay
void inDanhSachHanhKhach(string maCB)
{
    cout << "DA CHAY XONG HAM inDanhSachHanhKhach\n";
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {
        if (strcmp(current->data.maCB, maCB.c_str()) == 0)
        {
            // In tiêu đề
            cout << "=================================================================" << endl;
            cout << "DANH SACH HANH KHACH CHUYEN BAY " << maCB << endl;
            cout << "=================================================================" << endl;

            // In thông tin chuyến bay
            cout << "Ngay gio khoi hanh: " << current->data.ngayGioKhoiHanh.gio
                << ":" << current->data.ngayGioKhoiHanh.phut
                << " " << current->data.ngayGioKhoiHanh.ngay
                << "/" << current->data.ngayGioKhoiHanh.thang
                << "/" << current->data.ngayGioKhoiHanh.nam << endl;
            cout << "So hieu may bay: " << current->data.soHieuMB << endl;
            cout << "Noi den: " << current->data.sanBayDen << endl;
            cout << "---------------------------------------------" << endl;

            // In header bảng
            cout << setw(5) << "STT" << setw(10) << "SO VE"
                << setw(15) << "SO CMND" << setw(20) << "HO"
                << setw(20) << "TEN" << setw(10) << "PHAI" << endl;
            cout << "---------------------------------------------" << endl;

            // In danh sách hành khách
            int stt = 1;
            int soVeDaDat = 0;
            nodeVe* currentVe = current->data.dsVe;
            while (currentVe != NULL)
            {
                if (strlen(currentVe->data.soCMND) != 0)
                {
                    HanhKhach* hk = timHanhKhach(currentVe->data.soCMND);
                    if (hk)
                    {
                        cout << setw(5) << stt++ << setw(10)
                            << currentVe->data.soVe << setw(15)
                            << currentVe->data.soCMND << setw(20)
                            << hk->ho << setw(20) << hk->ten
                            << setw(10) << hk->phai << endl;
                        soVeDaDat++;
                    }
                }
                currentVe = currentVe->next;
            }

            // In tổng số vé
            cout << "---------------------------------------------" << endl;
            int tongSoVe = 0;
            currentVe = current->data.dsVe;
            while (currentVe != NULL)
            {
                tongSoVe++;
                currentVe = currentVe->next;
            }
            cout << "Tong so ve: " << tongSoVe << ", Da dat: "
                << soVeDaDat << ", Con trong: "
                << (tongSoVe - soVeDaDat) << endl;
            cout << "=================================================================" << endl;
            break;
        }
        current = current->next;
    }
}

// Hàm in danh sách hành khách trong cây nhị phân tìm kiếm vô file
void inDanhSachHanhKhachBSTtoFile(BSTNode* node)
{
    if (node == NULL)
        return;
    inDanhSachHanhKhachBSTtoFile(node->left);
    ofstream file("ds_hk.txt", ios::app);
    if (file.is_open())
    {
        file << node->data.soCMND << " "
            << node->data.ho << " "
            << node->data.ten << " "
            << node->data.phai << endl;
        file.close();
    }
    inDanhSachHanhKhachBSTtoFile(node->right);
}
void NhapVaChecksoCho(info_each_MayBay& mb)
{
    while (true)
    {
        cout << "Nhap so cho: ";
        string input;
        getline(cin, input);
        if (checkSo(input))
        {
            mb.soCho = stoi(input);
            if (mb.soCho > 20)
            {
                break;
            }
            else
            {
                cout << "So cho phai lon hon 20, vui long nhap lai\n";
            }
        }
        else
        {
            cout << "So cho phai lon hon 20, vui long nhap lai\n";
        }
    }
}
// Hàm lưu dữ liệu vào tệp
void LuuDanhSachMayBay()
{
    ofstream file("ds_mb.txt");
    if (file.is_open())
    {
        // Lưu các danh sách
        //  Lưu danh sách máy bay
        file << dsMayBay.soluongMayBay << endl;
        for (int i = 0; i < dsMayBay.soluongMayBay; ++i)
        {
            file << dsMayBay.nodes[i]->soHieuMB << " " << dsMayBay.nodes[i]->loaiMB << " " << dsMayBay.nodes[i]->soCho << endl;
        }
    }
    file.close();
}

// lưu thông tin khách hàng từ cây vào file
void LuuDanhSachHanhKhach()
{
    ofstream file("ds_hk.txt");
    if (file.is_open())
    {
        // Đếm số lượng hành khách
        int soLuongHanhKhach = 0;
        // Hàm đếm số lượng hành khách trong cây BST

        demHanhKhach(rootHanhKhach, soLuongHanhKhach);

        // Ghi số lượng hành khách
        file << soLuongHanhKhach << endl;
        ghiHanhKhachVaoFile(rootHanhKhach, file);
        file.close();
    }
}
void kiemTra()
{
    cout << "kiem tra danh sach may bay\n";
    cout << "viec kiem tra Danh sach may bay bi hoan:" << endl;
    /*for (int i = 0; i < dsMayBay.soluongMayBay; ++i)
    {
        cout << "So hieu: " << dsMayBay.nodes[i]->soHieuMB
            << ", Loai: " << dsMayBay.nodes[i]->loaiMB
            << ", So cho: " << dsMayBay.nodes[i]->soCho << endl;
    }*/

    nodeChuyenBay* current = head_DanhSachChuyenBay;
    cout << "viec kiem tra Danh sach chuyen bay bi hoan:" << endl;
    /*while (current != NULL)
    {
        cout << "Kiem tra danh sach chuyen bay\n";
        cout << "Ma CB: " << current->data.maCB
            << ", Ngay gio: " << current->data.ngayGioKhoiHanh.ngay << "/" << current->data.ngayGioKhoiHanh.thang << "/" << current->data.ngayGioKhoiHanh.nam
            << " " << current->data.ngayGioKhoiHanh.gio << ":" << current->data.ngayGioKhoiHanh.phut
            << ", Noi den: " << current->data.sanBayDen
            << ", Trang thai: " << current->data.trangThai
            << ", So hieu MB: " << current->data.soHieuMB << endl;
        current = current->next;
    }*/
}

// Hàm đọc dữ liệu từ tệp

void inDanhSachHanhKhachBST(BSTNode* node)
{
    if (node == NULL)
        return;

    inDanhSachHanhKhachBST(node->left);
    cout << "So CMND: " << node->data.soCMND
        << "\nHo: " << node->data.ho
        << "\nTen: " << node->data.ten
        << "\nPhai: " << node->data.phai << endl;
    inDanhSachHanhKhachBST(node->right);
}

void hienThiDanhSachVe(string maCB)
{
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {
        if (strcmp(current->data.maCB, maCB.c_str()) == 0)
        {
            cout << "=================================================================" << endl;
            cout << "DANH SACH VE CHUYEN BAY " << maCB << endl;
            cout << "=================================================================" << endl;
            cout << "Ngay khoi hanh: "
                << current->data.ngayGioKhoiHanh.gio
                << ":" << current->data.ngayGioKhoiHanh.phut
                << " " << current->data.ngayGioKhoiHanh.ngay
                << "/" << current->data.ngayGioKhoiHanh.thang
                << "/" << current->data.ngayGioKhoiHanh.nam << endl;
            int count = 0;
            nodeVe* currentVe = current->data.dsVe;
            while (currentVe != NULL)
            {
                cout << "[" << currentVe->data.soVe << "] "
                    << (strlen(currentVe->data.soCMND) == 0 ? "Available" : "Unavailable");

                count++;
                if (count % 4 == 0)
                    cout << endl;
                else
                    cout << "    "; // Khoảng cách giữa các vé

                currentVe = currentVe->next;
            }
            cout << endl
                << "---------------------------------------------" << endl;

            // Đếm số vé đã đặt và còn trống
            int soVeDaDat = 0;
            currentVe = current->data.dsVe;
            while (currentVe != NULL)
            {
                if (strlen(currentVe->data.soCMND) != 0)
                    soVeDaDat++;
                currentVe = currentVe->next;
            }

            cout << "Tong so ve: " << count << ", Da dat: "
                << soVeDaDat << ", Con trong: "
                << (count - soVeDaDat) << endl;
            cout << "=================================================================" << endl;
            break;
        }
        current = current->next;
    }
}
void thongKeSoLuotThucHienChuyenBay()
{
    // Đếm số lượt thực hiện chuyến bay cho từng máy bay bằng mảng con trỏ tới info_each_MayBay
    struct ThongKeMB
    {
        info_each_MayBay* mb; // trỏ trực tiếp tới info_each_MayBay
        int soLuot;
    };

    int soMayBay = dsMayBay.soluongMayBay;
    ThongKeMB* thongKe = new ThongKeMB[soMayBay];

    // Khởi tạo mảng
    for (int i = 0; i < soMayBay; ++i)
    {
        thongKe[i].mb = dsMayBay.nodes[i];
        thongKe[i].soLuot = 0;
    }

    // Đếm số lượt thực hiện chuyến bay cho từng máy bay
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {
        for (int i = 0; i < soMayBay; ++i)
        {
            if (strcmp(current->data.soHieuMB, thongKe[i].mb->soHieuMB) == 0)
            {
                thongKe[i].soLuot++;
                break;
            }
        }
        current = current->next;
    }

    // Sắp xếp giảm dần theo số lượt thực hiện (bubble sort)
    for (int i = 0; i < soMayBay - 1; ++i)
    {
        for (int j = i + 1; j < soMayBay; ++j)
        {
            if (thongKe[i].soLuot < thongKe[j].soLuot)
            {
                ThongKeMB tmp = thongKe[i];
                thongKe[i] = thongKe[j];
                thongKe[j] = tmp;
            }
        }
    }

    cout << left << setw(20) << "So hieu may bay" << setw(10) << "So luot thuc hien" << endl;
    for (int i = 0; i < soMayBay; ++i)
    {
        cout << left << setw(20) << thongKe[i].mb->soHieuMB << setw(10) << thongKe[i].soLuot << endl;
    }
    delete[] thongKe;
}
void inDanhSachVeTrong(string maCB)
{
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {

        if (strcmp(current->data.maCB, maCB.c_str()) == 0)
        {
            int count = 0;
            cout << "Danh sach ve con trong cua chuyen bay " << maCB << ":" << endl;
            nodeVe* currentVe = current->data.dsVe;
            while (currentVe != NULL)
            {

                count = (count + 1) % 4;
                if (count == 1)
                    cout << endl; // Mỗi 4 vé xuống dòng mới
                if (strlen(currentVe->data.soCMND) > 0)
                    cout << setw(8) << "XXX";
                else
                    cout << setw(8) << currentVe->data.soVe;

                currentVe = currentVe->next;
            }
            if (count != 0)
                cout << endl; // Kết thúc dòng nếu còn vé chưa in
            return;
        }
        current = current->next;
    }
}
void inDanhSachChuyenBayTrongNgay(tgian time, string noiDen)
{
    cout << "Danh sach chuyen bay trong ngay " << time.ngay << "/" << time.thang << "/" << time.nam << " den noi " << noiDen << " ma con ve:" << endl;
    bool flag = false;
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {

        if (current->data.sanBayDen == noiDen && current->data.trangThai == 1 &&
            current->data.ngayGioKhoiHanh.ngay == time.ngay &&
            current->data.ngayGioKhoiHanh.thang == time.thang &&
            current->data.ngayGioKhoiHanh.nam == time.nam)
        {
            flag = true;
            cout << "Ma CB: " << current->data.maCB
                << ", Gio khoi hanh: " << current->data.ngayGioKhoiHanh.gio << ":" << current->data.ngayGioKhoiHanh.phut
                << ", Ngay khoi hanh: " << current->data.ngayGioKhoiHanh.ngay << "/" << current->data.ngayGioKhoiHanh.thang << "/" << current->data.ngayGioKhoiHanh.nam
                << ", So hieu MB: " << current->data.soHieuMB << endl;
            //cout << "Danh sach ve con trong:" << endl;
            
            cout << "\n------------------------------------------------------------------------" << endl;
        }
        current = current->next;
    }
    if (!flag)
        cout << "Khong tim thay bat ki chuyen bay nao\n";
}
// Hàm giải phóng bộ nhớ cho cây BST
void giaiPhongCayBST(BSTNode* node)
{
    if (node == nullptr)
        return;

    giaiPhongCayBST(node->left);
    giaiPhongCayBST(node->right);

    delete node;
}

// Hàm giải phóng bộ nhớ cho danh sách liên kết vé
void giaiPhongDanhSachVe(nodeVe* head)
{
    while (head != nullptr)
    {
        nodeVe* temp = head;
        head = head->next;
        delete temp;
    }
}

// Hàm giải phóng bộ nhớ cho danh sách liên kết chuyến bay
void giaiPhongDanhSachChuyenBay(nodeChuyenBay* head)
{
    while (head != nullptr)
    {
        nodeChuyenBay* temp = head;
        head = head->next;

        // Giải phóng danh sách vé của chuyến bay
        giaiPhongDanhSachVe(temp->data.dsVe);

        delete temp;
    }
}

// Hàm giải phóng bộ nhớ cho danh sách máy bay
void giaiPhongDanhSachMayBay(nodeMayBay& dsMayBay)
{
    for (int i = 0; i < dsMayBay.soluongMayBay; ++i)
    {
        delete dsMayBay.nodes[i];
    }
    dsMayBay.soluongMayBay = 0;
}

// Hàm tổng hợp giải phóng toàn bộ bộ nhớ
void giaiPhongBoNho()
{
    // Giải phóng cây BST của hành khách
    giaiPhongCayBST(rootHanhKhach);
    rootHanhKhach = nullptr;

    // Giải phóng danh sách chuyến bay
    giaiPhongDanhSachChuyenBay(head_DanhSachChuyenBay);
    head_DanhSachChuyenBay = nullptr;

    // Giải phóng danh sách máy bay
    giaiPhongDanhSachMayBay(dsMayBay);
}
// nhập và check lựa chọn menu 1
int NhapVaCheckLuaChon()
{
    int x;
    while (true)
    {
        cout << "Moi ban nhap lua chon: (1/2)?   ";
        cin >> x;
        if (x == 1)
        {
            return 1;
        }
        if (x == 2)
        {
            return 2;
        }
        else
        {
            cout << "Lua chon khong hop le, vui long chi nhap (1/2)\n";
        }
    }
}
// kiểm tra họ
string NhapVaCheckHo(HanhKhach& hk)
{
    cout << "Nhap ho: ";
    while (cin >> hk.ho)
    {
        bool chiToanChuCai = true;
        for (char c : hk.ho)
        {
            if (!isalpha(c))
            {
                chiToanChuCai = false;
                break;
            }
        }
        if (chiToanChuCai)
        {
            break;
        }
        cout << "Ho khong hop le! Ho chi duoc chua chu cai. Vui long nhap lai.\n";
        cout << "Nhap ho: ";
    }
    return hk.ho;
}
// kiểm tra tên
string NhapVaCheckTen(HanhKhach& hk)
{
    while (true)
    {
        cout << "Nhap ten: ";
        cin.ignore();
        getline(cin, hk.ten); // Đọc cả dòng bao gồm khoảng trắng
        bool chiToanChuCai = true;
        for (char c : hk.ten)
        {
            if (!isalpha(c) && c != ' ')
            { // Cho phép khoảng trắng
                chiToanChuCai = false;
                break;
            }
        }
        if (chiToanChuCai)
        {
            break;
        }
        cout << "Ten khong hop le! Ten chi duoc chua chu cai. Vui long nhap lai.\n";
    }
    return hk.ten;
}
string NhapVaCheckPhai(HanhKhach& hk)
{
    while (true)
    {
        cout << "Nhap Gioi Tinh (Nam/Nu): ";
        cin >> hk.phai;
        if (hk.phai == "Nam" || hk.phai == "Nu")
        {
            cout << "Da nhap Gioi Tinh thanh cong! \n";
            break;
        }
        cout << "Phai khong hop le, vui long nhap dung dinh dang (Nam/Nu)\n";
    }
    return hk.phai;
}
////check số CMND
// void CheckSoCMND() {
//     while (true) {
//         //kiểm tra độ dài
//         while (true) {
//             int SoKyTusoCMND = 0;
//             while (soCMND[SoKyTusoCMND] != '\0') {
//                 SoKyTusoCMND += 1;
//             }
//             if (SoKyTusoCMND != 14) {
//                 cout << "So CMND phai co 14 so, vui long thu lai\n";
//                 cout << "Moi ban nhap so can cuoc cong dan: ";
//                 cin >> soCMND;
//             }
//             else {
//                 bool DungDinhDang = true;
//                 for (int i = 0; i < SoKyTusoCMND; i++) {
//                     if (!isdigit(soCMND[i]) || soCMND[i] == ' ') {
//                         DungDinhDang = false;
//                         break;
//                     }
//     }
// }
// nhập và check số CMND
int NhapVaCheckSoCMND(char* soCMND)
{
    // kiểm tra độ dài
    cin >> soCMND;
    while (true)
    {
        int SoKyTusoCMND = 0;
        // đếm số lượng ký tự
        while (soCMND[SoKyTusoCMND] != '\0')
        {
            SoKyTusoCMND += 1;
        }
        if (SoKyTusoCMND != 14) // && SoKyTusoCMND != 9)
        {
            cout << "So CMND phai co 14 so, vui long thu lai\n"; // hoac 9 chu so, vui long thu lai\n";
            cin >> soCMND;
            continue;
        }
        else
        {
            bool DinhDangSo = true;
            bool DinhDangKhoangTrang = true;
            for (int i = 0; i < SoKyTusoCMND; i++)
            {
                if (!isdigit(soCMND[i]))
                {
                    DinhDangSo = false;
                    cout << "Vui long chi nhap so\n";
                }
                if (soCMND[i] == ' ')
                {
                    DinhDangKhoangTrang = false;
                    cout << "Vui long khong nhap khoang trang\n";
                }
            }
            if (DinhDangSo && DinhDangKhoangTrang && (searchSoCMND(rootHanhKhach, soCMND)))
            {
                cout << "Chao mung ban da quay tro lai\n";
                return 1;
            }
            else if (DinhDangSo && DinhDangKhoangTrang && !(searchSoCMND(rootHanhKhach, soCMND)))
            {
                cout << "Chao mung khach hanh moi da den voi VN AIRLINES\n";
                return 2;
            }
            // không đúng định dạng bắt nhập lại
            cout << "Moi ban nhap so can cuoc cong dan: ";
            cin >> soCMND;
        }
    }
}
string NhapVaCheckSoCMND2(HanhKhach& hk)
{
    // kiểm tra độ dài
    cin >> hk.soCMND;
    while (true)
    {
        int SoKyTusoCMND = 0;
        // đếm số lượng ký tự
        while (hk.soCMND[SoKyTusoCMND] != '\0')
        {
            SoKyTusoCMND += 1;
        }
        if (SoKyTusoCMND != 14) // && SoKyTusoCMND != 9)
        {
            cout << "So CMND phai co 14 chu so, vui long thu lai\n";
            cin >> hk.soCMND;
            continue;
        }
        else
        {
            bool DinhDangSo = true;
            bool DinhDangKhoangTrang = true;
            for (int i = 0; i < SoKyTusoCMND; i++)
            {
                if (!isdigit(hk.soCMND[i]))
                {
                    DinhDangSo = false;
                    cout << "Vui long chi nhap so\n";
                }
                if (hk.soCMND[i] == ' ')
                {
                    DinhDangKhoangTrang = false;
                    cout << "Vui long khong nhap khoang trang\n";
                }
            }

            if (DinhDangSo && DinhDangKhoangTrang && !(searchSoCMND(rootHanhKhach, hk.soCMND)))
            {
                return hk.soCMND;
            }
            // không đúng định dạng bắt nhập lại
            cout << "Moi ban nhap so can cuoc cong dan: ";
            cin >> hk.soCMND;
        }
    }
}
// kiểm tra số vé
bool CheckSoVe(string maCB, int soVe)
{
    // Kiểm tra số vé phải dương
    if (soVe <= 0)
    {
        cout << "So ve khong hop le! So ve phai la so duong." << endl;
        return false;
    }

    // Tìm chuyến bay
    nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL)
    {
        if (strcmp(maCB.c_str(), current->data.maCB) == 0)
        {
            // Tìm số chỗ ngồi từ thông tin máy bay
            int soCho = 0;
            for (int i = 0; i < dsMayBay.soluongMayBay; ++i)
            {
                if (strcmp(dsMayBay.nodes[i]->soHieuMB, current->data.soHieuMB) == 0)
                {
                    soCho = dsMayBay.nodes[i]->soCho;
                    break;
                }
            }

            // Kiểm tra số vé không vượt quá số lượng vé tối đa
            if (soVe > soCho)
            {
                cout << "So ve vuot qua so luong ve toi da cua chuyen bay!" << endl;
                return false;
            }

            // Kiểm tra vé có tồn tại trong chuyến bay không
            nodeVe* currentVe = current->data.dsVe;
            while (currentVe != NULL)
            {
                if (currentVe->data.soVe == soVe)
                {
                    return true; // Tìm thấy vé
                }
                currentVe = currentVe->next;
            }

            cout << "Khong tim thay ve trong chuyen bay!" << endl;
            return false;
        }
        current = current->next;
    }

    cout << "Khong tim thay chuyen bay!" << endl;
    return false;
}
void NhapVaCheckmaCB(ChuyenBay& cb)
{
    while (true)
    {
        cout << "Nhap ma chuyen bay: ";
        cin >> cb.maCB;
        if (!searchChuyenBay(cb.maCB))
        {
            cout << "Ma chuyen bay khong ton tai,vui long thu lai\n";
            continue;
        }
        break;
    }
}
void NhapVaCheckloaiMB(info_each_MayBay& mb)
{
    while (true)
    {
        cout << "Nhap loai may bay: ";
        cin >> mb.loaiMB;
        if (searchLoaiMB(mb.loaiMB))
        {
            break;
        }
        else
        {
            cout << "Loai may bay khong ton tai, vui long nhap lai\n";
        }
    }
}

void NhapVaChecksanBayDen(ChuyenBay& cb)
{
    while (true)
    {
        cout << "Nhap san bay den: ";
        cin >> cb.sanBayDen;
        bool ToanChuCai = true;
        for (char c : cb.sanBayDen)
        {
            if (!isalpha(c))
            {
                ToanChuCai = false;
                cout << "San Bay Den Khong Duoc Co So Hay Ki Tu Dac Biet\n";
                break;
            }
        }
        if (ToanChuCai)
        {
            cout << "Da Nhap sanBayDen thanh cong\n";
            return;
        }
    }
}
bool NhapVaChecksoHieuMB(info_each_MayBay& mb)
{
    while (true)
    {
        cout << "Moi ban nhap So Hieu May Bay da ton tai :";
        cin >> mb.soHieuMB;
        for (int i = 0; i < dsMayBay.soluongMayBay; ++i)
        {
            if (strcmp(dsMayBay.nodes[i]->soHieuMB, mb.soHieuMB) == 0)
            {
                cout << "So hieu may bay hop le\n";
                return true;
            }
        }
        cout << "Khong tim thay so hieu may bay,vui long kiem tra lai\n";
    }
}

void NhapVaChecksoHieuMBChoChuyenBay(ChuyenBay& cb)
{
    while (true)
    {
        cout << "Nhap so hieu may bay: ";
        cin >> cb.soHieuMB;
        if (searchSoHieuMB(cb.soHieuMB))
        {
            cout << "So hieu may bay hop le\n";
            break;
        }
        else
        {
            cout << "So hieu may bay khong ton tai, vui long nhap lai!\n";
        }
    }
}

void hienThiMenu2();
void hienThiMenu3();
void hienThiMenu4();
void hienThiMenu5();
void hienThiMenu1()
{
    int x;
    while (true)
    {
        cout << "CHAO MUNG BAN DEN VOI HANG HANG KHONG VN AIRLINE:\n";
        cout << "BAN LA QUAN TRI VIEN HAY KHACH HANG?\n";
        cout << "1.QUAN TRI VIEN\n";
        cout << "2.KHACH HANG\n";
        int x = NhapVaCheckLuaChon();
        if (x == 1)
        {
            hienThiMenu2();
            break;
        }
        else if (x == 2)
        {
            system("cls");
            hienThiMenu3();
            break;
        }
    }
}
// Menu quan tri vien
void hienThiMenu2()
{
    system("cls");
    cout << "XIN LOI, HIEN TAI QUAN TRI VIEN CHUA DUOC CAP NHAT! \n";
    string getout;
    while (true)
    {
        cout << "QUAY LAI HAY KET THUC CHUONG TRINH (Y/N)    :";
        cin >> getout;
        if (getout == "Y")
        {
            system("cls");
            break;
        }
        else if (getout == "N")
        {
            cout << "TAM BIET! ";
            exit(0);
        }
        else
        {
            cout << "CU PHAP KHONG HOP LE, VUI LONG THU LAI ";
        }
    }
}

// menu hanh khach
void hienThiMenu3()
{
    system("cls");
    cout << "DANG NHAP: \n";

    HanhKhach hk;
    cout << "Moi ban nhap so CMND :";
    int x = NhapVaCheckSoCMND(hk.soCMND);
    if (rootHanhKhach != nullptr && x == 1)
    {
        inThongTinHanhKhach(hk.soCMND);
    }
    if (rootHanhKhach != nullptr && x == 2)
    {
        NhapVaCheckHo(hk);
        cin.ignore();
        NhapVaCheckTen(hk);
        cout << "Hanh khach da duoc them vao he thong!" << endl;
    }

    // Thêm hành khách vào cây BST
    update_root_HanhKhach(hk);

    system("pause");
    system("cls");
}
void hienThiMenu4()
{
    cout << "CAC CHUYEN BAY \n";
    cout << left << setw(20) << "MA CHUYEN BAY"
        << setw(25) << "SO HIEU MAY BAY"
        << setw(30) << "THOI GIAN KHOI HANH"
        << setw(20) << "NOI DEN"
        << setw(10) << "TINH TRANG" << endl;
    cout << string(105, '-') << endl;

    nodeChuyenBay* current = head_DanhSachChuyenBay;
    if (current == NULL)
    {
        cout << "Khong co chuyen bay nao de hien thi!\n";
        return;
    }

    while (current != NULL)
    {
        // Định dạng thời gian
        int state = current->data.trangThai;
        stringstream timeStr;
        timeStr << setfill('0') << setw(2) << current->data.ngayGioKhoiHanh.gio << ":"
            << setfill('0') << setw(2) << current->data.ngayGioKhoiHanh.phut << " "
            << setfill('0') << setw(2) << current->data.ngayGioKhoiHanh.ngay << "/"
            << setfill('0') << setw(2) << current->data.ngayGioKhoiHanh.thang << "/"
            << current->data.ngayGioKhoiHanh.nam;



        cout << left << setw(20) << current->data.maCB
            << setw(25) << current->data.soHieuMB
            << setw(30) << timeStr.str()
            << setw(20) << current->data.sanBayDen
            << setw(10) << ((state == 1) ? "Con ve" : ((state == 2) ? "Het ve" : (state == 0) ? "Da huy" : "Hoan tat")) << endl;

        current = current->next;
    }
    cout << string(105, '-') << endl;
    hienThiMenu5();
}
// Hàm hiển thị menu
void hienThiMenu5()
{
    cout << "=================================================================" << endl;
    cout << "QUAN LY CHUYEN BAY NOI DIA" << endl;
    // aa
    cout << "1. Them may bay" << endl;
    cout << "2. Xoa may bay" << endl;
    cout << "3. Hieu chinh may bay" << endl;
    // bb
    cout << "4. Them chuyen bay" << endl;
    cout << "5. Hieu chinh ngay gio khoi hanh cua chuyen bay" << endl;
    cout << "6. Huy chuyen bay" << endl;
    // cc
    cout << "7. Dat ve" << endl;
    // dd
    cout << "8. Huy ve" << endl;
    // ee
    // ff
    cout << "9. In danh sach may bay trong ngay A den noi X ma con ve" << endl;
    // gg
    cout << "10. In danh sach ve con trong cua chuyen bay X" << endl;
    cout << "11. Thong ke so chuyen bay cua tung may bay" << endl;
    cout << "12. In danh sach may bay" << endl;
    cout << "13. In danh sach chuyen bay" << endl;
    cout << "14. In danh sach hanh khach" << endl;
    cout << "0. Thoat" << endl;
    cout << "=================================================================" << endl;
    cout << "Nhap lua chon cua ban: ";
}
bool kiemTraChuyenTrangThai(ChuyenBay& cb, int trangThaiMoi);
void xuLyLuaChon(int luaChon)
{
    // system("cls");
    switch (luaChon)
    {
        ///aaaaaaa / Cập nhập danh sách các máy bay(thêm / xóa / hiệu chỉnh)
    case 1: // Thêm máy bay
    {
        info_each_MayBay* mb = new info_each_MayBay;
        do
        {
            cout << "Nhap so hieu may bay: ";
            cin >> mb->soHieuMB;
            if (searchSoHieuMB(mb->soHieuMB))
            {
                cout << "So hieu may bay da ton tai, vui long nhap lai!\n";
            }
        } while (searchSoHieuMB(mb->soHieuMB));

        cout << "Nhap loai may bay: ";
        cin >> mb->loaiMB;
        cin.ignore();
        NhapVaChecksoCho(*mb);
        {
            themMayBay(mb);
            cout << "Da them may bay thanh cong!" << endl;
        }
        system("pause");
        break;
    }
    //aaaaaaaaaa
    case 2: // Xóa máy bay
    {
        char soHieuMB[15];
        cout << "Nhap . de huy xoa may bay" << endl;
        cout << "Nhap so hieu may bay can xoa: ";
        cin >> soHieuMB;
        while (soHieuMB[0] != '.')
        {
            if (searchSoHieuMB(soHieuMB))
            {
                xoaMayBay(soHieuMB);
                cout << "Da xoa may bay thanh cong!" << endl;
                break;
            }
            else
            {
                cout << "So hieu may bay khong ton tai, vui long nhap lai!" << endl;
                cin >> soHieuMB;
            }
        }
        system("pause");
        break;
    }//aaaaaaaaaaaaaaaaa
    case 3: // Hiệu chỉnh máy bay
    {
        info_each_MayBay mb_tmp;
        cout << "Nhap so hieu may bay can hieu chinh: ";
        cin >> mb_tmp.soHieuMB;
        if (searchSoHieuMB(mb_tmp.soHieuMB))
        {
            cout << "Da tim thay may bay voi so hieu: " << mb_tmp.soHieuMB << endl;
            string str_tmp;
            cout << "Nhap loai may bay moi: ";
            cin >> mb_tmp.loaiMB;
            cout << "Nhap so cho moi: ";
            cin.ignore();
            while (true)
            {

                getline(cin, str_tmp);
                if (checkSo(str_tmp))
                {
                    mb_tmp.soCho = stoi(str_tmp);
                    break;
                }
                else
                {
                    cout << "So cho phai la so nguyen, vui long thu lai\n";
                    cout << "Nhap so cho moi: ";
                }
            }
            hieuChinhMayBay(mb_tmp.soHieuMB, mb_tmp.loaiMB, mb_tmp.soCho);
            cout << "Da hieu chinh may bay thanh cong!" << endl;
            system("pause");
        }
        else
        {
            cout << "Khong tim thay may bay voi so hieu: " << mb_tmp.soHieuMB << endl;
            cout << "Vui long kiem tra lai!\n";
            system("pause");
        }
        break;
    }//bbbbbb
    case 4: // Thêm chuyến bay
    {
        ChuyenBay cb;
        while (true)
        {
            cout << "Moi ban nhap ma chuyen bay moi :";
            while (cin >> cb.maCB)
            {
                if (searchChuyenBay(cb.maCB))
                {
                    cout << "Ma chuyen bay da ton tai, vui long nhap ma chuyen bay moi\n";
                    cout << "Moi ban nhap ma chuyen bay moi ";
                }
                else
                {
                    cout << "Da nhap ma chuyen bay moi thanh cong\n";
                    break;
                }
            }
            break;
        }
        while (true)
        {
            cout << "Nhap ngay gio khoi hanh (ngay thang nam gio phut): ";
            string ngay, thang, nam, gio, phut;
            cin >> ngay >> thang >> nam >> gio >> phut;

            // Kiểm tra định dạng số
            if (!checkSo(ngay) || !checkSo(thang) || !checkSo(nam) || !checkSo(gio) || !checkSo(phut))
            {
                cout << "Ngay gio khoi hanh khong hop le, vui long nhap lai\n";
                continue;
            }

            int ngayInt = stoi(ngay);
            int thangInt = stoi(thang);
            int namInt = stoi(nam);
            int gioInt = stoi(gio);
            int phutInt = stoi(phut);

            // Khởi tạo các cờ
            bool FlagNgay = true;
            bool FlagThang = true;
            bool FlagNam = true;
            bool FlagGio = true;
            bool FlagPhut = true;
            bool coLoi = false;

            // Kiểm tra ngày
            if (ngayInt < 1 || ngayInt > 31)
            {
                cout << "Ngay khong hop le! Ngay phai tu 1 den 31\n";
                FlagNgay = false;
            }

            // Kiểm tra tháng
            if (thangInt < 1 || thangInt > 12)
            {
                cout << "Thang khong hop le! Thang phai tu 1 den 12\n";
                FlagThang = false;
            }

            // Kiểm tra năm
            if (namInt < 2025)
            {
                cout << "Nam khong hop le! Nam phai tu 2025 tro len\n";
                FlagNam = false;
            }

            // Kiểm tra giờ
            if (gioInt < 0 || gioInt > 23)

            {
                cout << "Gio khong hop le! Gio phai tu 0 den 23\n";
                FlagGio = false;
            }

            // Kiểm tra phút
            if (phutInt < 0 || phutInt > 59)
            {
                cout << "Phut khong hop le! Phut phai tu 0 den 59\n";
                FlagPhut = false;
            }
            if (!FlagNgay || !FlagThang || !FlagNam || !FlagGio || !FlagPhut)
                continue;

            // Nếu tất cả đều hợp lệ, lưu vào cb
            cb.ngayGioKhoiHanh.ngay = ngayInt;
            cb.ngayGioKhoiHanh.thang = thangInt;
            cb.ngayGioKhoiHanh.nam = namInt;
            cb.ngayGioKhoiHanh.gio = gioInt;
            cb.ngayGioKhoiHanh.phut = phutInt;
            break;
        }
        NhapVaChecksanBayDen(cb);
        cout << "Nhap trang thai (0: huy, 1: con ve, 2: het ve, 3: hoan tat): ";
        while (true)
        {
            if (cin >> cb.trangThai)
            {
                if (cb.trangThai >= 0 && cb.trangThai <= 3)
                {
                    if (kiemTraChuyenTrangThai(cb, cb.trangThai))
                    { // Đổi tên hàm ở đây
                        break;
                    }
                }
            }
            // Xóa trạng thái lỗi và buffer input
           /* cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');*/
            cout << "Trang thai khong hop le (0~3), vui long nhap lai!\n";
            cout << "Nhap trang thai (0: huy, 1: con ve, 2: het ve, 3: hoan tat): ";
        }
        NhapVaChecksoHieuMBChoChuyenBay(cb);
        themChuyenBay(cb); // Thêm chuyến bay và cập nhật file
        system("cls");     // Xóa màn hình cũ
        hienThiMenu4();    // Hiển thị danh sách chuyến bay
        system("pause");
        break;
    }//bbbbbbbbbb
    case 5: // Hiệu chỉnh ngày giờ khởi hành của chuyến bay
    {
        while (true)
        {
            char maCB[15];
            cout << "Nhap ma chuyen bay can hieu chinh: ";
            cin >> maCB;
            if (hieuChinhChuyenBay(maCB))
            {
                LuuDanhSachChuyenBay();
                hienThiMenu4();
                break;
            }
        }
        system("pause");
        break;
    }//cccccccccc
    case 6: // Hủy chuyến bay
    {
        char maCB[15];
        cout << "Nhap ma chuyen bay can huy: ";
        cin >> maCB;
        huyChuyenBay(maCB);
        LuuDanhSachChuyenBay();
        hienThiMenu4();
        
        system("pause");
        break;
    }//ccccccccccc
    case 7: // Đặt vé
    {
        char maCB[15];
        Ve ve;
        ChuyenBay cb;

        // kiểm tra mã chuyến bay
        NhapVaCheckmaCB(cb);

        // Kiểm tra trạng thái chuyến bay
        if (!kiemTraTrangThaiChuyenBay(cb.maCB))
        {
            break;
        }

        // Hiển thị danh sách vé
        hienThiDanhSachVe(cb.maCB);

        // kiểm tra số CMND
        while (true)
        {
            cout << "Moi ban nhap so can cuoc cong dan: ";
            cin >> ve.soCMND;

            if (searchSoCMND(rootHanhKhach, ve.soCMND))
            {
                cout << "So can cuoc cong dan hop le\n";
                inThongTinHanhKhach(ve.soCMND);
                break;
            }

            cout << "Khong ton tai so CMND, ban muon:\n";
            cout << "1. Nhap lai so CMND\n";
            cout << "2. Dien thong tin moi\n";

            char x;
            cin >> x;

            if (x == '1')
            {
                continue; // QUAY LẠI VÒNG LẶP để nhập lại số CMND
            }
            else if (x == '2')
            {
                HanhKhach hk;
                cout << "Moi ban nhap so CMND\n";
                NhapVaCheckSoCMND2(hk);
                if (!searchSoCMND(rootHanhKhach, hk.soCMND))
                {
                    NhapVaCheckHo(hk);
                    NhapVaCheckTen(hk);
                    NhapVaCheckPhai(hk);
                    update_root_HanhKhach(hk);
                    cout << "Hanh khach da duoc them vao he thong!" << endl;
                    strcpy(ve.soCMND, hk.soCMND);
                    break; // THOÁT vòng lặp vì đã có CMND hợp lệ
                }
                else
                {
                    cout << "So CMND nay da ton tai!\n";
                }
            }
            else
            {
                cout << "Chi nhap 1 hoac 2!\n";
            }
        }

        while (true)
        {
            cout << "Moi ban nhap so ve ";
            if (cin >> ve.soVe)
            {
                break;
            }
        }
        datVe(cb.maCB, ve);
        system("pause");
        break;
    }
    //dddddddddd
    case 8: // Hủy vé
    {
        string maCB, tmp;
        int soVe, choice;
        cout << "Nhap ma chuyen bay: ";
        cin >> maCB;
        do
        {
            cout << "Nhap lua chon cua ban: \n";
            cout << "1. Huy ve theo so ve\n";
            cout << "2. Huy ve theo so can cuoc cong dan\n";
            cin >> choice;
        } while (choice < 1 || choice > 2);
        if (choice == 1)
        {
            do
            {
                cout << "Nhap so ve cua ban: ";
                cin >> tmp;
                if (checkSo(tmp))
                {
                    soVe = stoi(tmp);
                }
                else
                {
                    soVe = -1; // Đặt giá trị không hợp lệ để lặp lại
                    cout << "So ve khong hop le! Vui long nhap lai.\n";
                }
            } while (soVe <= 0); // Đảm bảo số vé là số dương
            huyVe(maCB, soVe);
        }
        else if (choice == 2)
        {
            char soCMND[15];
            cout << "Nhap so can cuoc cong dan: ";
            cin >> tmp;
            while (true)
            {
                if (checkSo(tmp))
                {
                    strcpy(soCMND, tmp.c_str());
                    break; // Thoát vòng lặp nếu nhập hợp lệ
                }
                else
                {
                    cout << "So can cuoc cong dan khong hop le! Vui long nhap lai.\n";
                    cout << "Nhap so can cuoc cong dan: ";
                    cin >> tmp;
                }
            }
            // Chuyển đổi chuỗi sang char array
            soCMND[14] = '\0'; // Đảm bảo kết thúc chuỗi
            // Kiểm tra số CMND có hợp lệ không
            if (!searchSoCMND(rootHanhKhach, soCMND))
            {
                cout << "So can cuoc cong dan khong ton tai trong he thong!\n";
                system("pause");
                return; // Thoát nếu không tìm thấy số CMND
            }
            // Nếu hợp lệ thì tiến hành hủy vé
            huyVe(maCB, soCMND);
        }

        system("pause");
        break;
    }
    //eeeeee
    case 9: // In danh sách chuyến bay trong ngày đến nơi X mà còn vé
    {
        string noiDen, tmp;
        tgian time;
        do
        {
            cout << "Nhap ngay: ";
            cin >> tmp;
            if (checkSo(tmp))
            {
                time.ngay = stoi(tmp);
            }
            else
            {
                time.ngay = 0; // Đặt giá trị không hợp lệ để lặp lại
                cout << "Ngay khong hop le! Vui long nhap lai.\n";
            }
        } while (time.ngay < 1 || time.ngay > 31);
        do
        {
            cout << "Nhap thang: ";
            cin >> tmp;
            if (checkSo(tmp))
            {
                time.thang = stoi(tmp);
            }
            else
            {
                time.thang = 0; // Đặt giá trị không hợp lệ để lặp lại
                cout << "Thang khong hop le! Vui long nhap lai.\n";
            }
        } while (time.thang < 1 || time.thang > 12);

        time.nam = 0;
        do
        {
            cout << "Nhap nam: ";
            cin >> tmp;
            if (checkSo(tmp))
            {
                time.nam = stoi(tmp);
            }
            else
            {
                time.nam = 0; // Đặt giá trị không hợp lệ để lặp lại
                cout << "Nam khong hop le! Vui long nhap lai.\n";
            }
        } while (time.nam <= 0);
        cout << "Nhap noi den: ";
        cin >> noiDen;
        inDanhSachChuyenBayTrongNgay(time, noiDen);
        system("pause");
        break;
    }//fffffffff
    case 10: // In danh sách vé còn trống của chuyến bay X
    {
        ChuyenBay cb;
        NhapVaCheckmaCB(cb);
        inDanhSachVeTrong(cb.maCB);
        system("pause");
        break;
    }

    case 11: // Thống kê số chuyến bay của từng máy bay
    {
        thongKeSoLuotThucHienChuyenBay();
        system("pause");
        break;
    }
    case 12: // In danh sách máy bay
    {
        cout << "Danh sach may bay:" << endl;
        for (int i = 0; i < dsMayBay.soluongMayBay; ++i)
        {
            cout << "So Hieu: " << dsMayBay.nodes[i]->soHieuMB
                << " Loai May Bay: " << dsMayBay.nodes[i]->loaiMB
                << " So Cho Ngoi: " << dsMayBay.nodes[i]->soCho << endl;
        }
        system("pause");
        break;
    }
    case 13: // In danh sách chuyến bay
    {
        cout << "Danh sach chuyen bay:" << endl;
        nodeChuyenBay* current = head_DanhSachChuyenBay;
        while (current != NULL)
        {
            cout << "Ma CB: " << current->data.maCB
                << ", Noi den: " << current->data.sanBayDen
                << ", Trang thai: " << current->data.trangThai
                << ", So hieu MB: " << current->data.soHieuMB << endl;
            current = current->next;
        }
        system("pause");
        break;
    }
    case 14: // In danh sách hành khách
    {
        ChuyenBay cb;
        NhapVaCheckmaCB(cb);
        cout << "\nDANH SACH HANG KHACH THUOC CHUYEN BAY";
        inDanhSachHanhKhach(cb.maCB);
        // inDanhSachHanhKhachBST(rootHanhKhach);
        system("pause");
        break;
    }
    // case 16: //Nhap thong tin hanh khach
    //{
    //     info_customer(&HanhKhach);
    // }
    case 0:
    { // Thoát chương trình
        cout << "Thoat chuong trinh. Tam biet!" << endl;
        LuuDanhSachHanhKhach();
        giaiPhongBoNho();
        thoat = true;
        return;
    }
    default: // nếu số bạn nhập không nằm trong 0 đến 15 thì lỗi xảy ra
    {
        cout << "Lua chon khong hop le. Vui long nhap so tu 0 den 15!" << endl;
        cin.clear();                                         // Xóa trạng thái lỗi
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Xóa buffer input
        system("pause");
    }
    }
}

void inThongTinHanhKhach(const char* soCMND)
{
    HanhKhach* hk = timHanhKhach(soCMND);
    if (hk)
    {
        cout << "\nTHONG TIN HANH KHACH:" << endl;
        cout << "------------------------" << endl;
        cout << "So CMND: " << hk->soCMND << endl;
        cout << "Ho: " << hk->ho << endl;
        cout << "Ten: " << hk->ten << endl;
        cout << "Gioi tinh: " << hk->phai << endl;
        cout << "------------------------" << endl;
        delete hk; // Giải phóng bộ nhớ
    }
    else
    {
        cout << "Khong tim thay hanh khach voi so CMND: " << soCMND << endl;
    }
}

// Helper function to get current time
tgian getCurrentTime()
{
    time_t now = time(0);
    tm* ltm = localtime(&now);
    tgian current;
    current.ngay = ltm->tm_mday;
    current.thang = ltm->tm_mon + 1;
    current.nam = ltm->tm_year + 1900;
    current.gio = ltm->tm_hour;
    current.phut = ltm->tm_min;
    return current;
}

// Helper function to compare two times
bool isTimeGreaterOrEqual(tgian t1, tgian t2)
{
    if (t1.nam != t2.nam)
        return t1.nam > t2.nam;
    if (t1.thang != t2.thang)
        return t1.thang > t2.thang;
    if (t1.ngay != t2.ngay)
        return t1.ngay > t2.ngay;
    if (t1.gio != t2.gio)
        return t1.gio > t2.gio;
    return t1.phut >= t2.phut;
}

// Helper function to check if flight has departed
bool hasFlightDeparted(tgian departureTime)
{
    return isTimeGreaterOrEqual(getCurrentTime(), departureTime);
}

// Thêm khai báo hàm ở đầu file, sau các khai báo struct
bool kiemTraChuyenTrangThai(ChuyenBay& cb, int trangThaiMoi)
{
    tgian currentTime = getCurrentTime();
    bool daKhoiHanh = isTimeGreaterOrEqual(currentTime, cb.ngayGioKhoiHanh);

    // Tự động chuyển sang hoàn tất nếu đã qua thời gian khởi hành
    if (daKhoiHanh && (cb.trangThai == 1 || cb.trangThai == 2))
    {
        cb.trangThai = 3;
        cout << "Chuyến bay đã hoàn tất do đã qua thời gian khởi hành" << endl;
        return true;
    }

    // Kiểm tra chuyển trạng thái
    switch (trangThaiMoi)
    {
    case 0: // Hủy chuyến
        if (daKhoiHanh)
        {
            cout << "Không thể chuyển trạng thái vì chuyến bay đã khởi hành" << endl;
            return false;
        }
        if (cb.trangThai == 3)
        {
            cout << "Không thể chuyển trạng thái vì chuyến bay đã hoàn tất" << endl;
            return false;
        }
        return true;

    case 1: // Còn vé
        if (daKhoiHanh)
        {
            cout << "Không thể chuyển trạng thái vì chuyến bay đã khởi hành" << endl;
            return false;
        }
        if (cb.trangThai == 3)
        {
            cout << "Không thể chuyển trạng thái vì chuyến bay đã hoàn tất" << endl;
            return false;
        }
        if (cb.trangThai == 0)
        {
            cout << "Không thể chuyển trạng thái vì chuyến bay đã bị hủy" << endl;
            return false;
        }
        return true;

    case 2: // Hết vé
        if (daKhoiHanh)
        {
            cout << "Không thể chuyển trạng thái vì chuyến bay đã khởi hành" << endl;
            return false;
        }
        if (cb.trangThai == 3)
        {
            cout << "Không thể chuyển trạng thái vì chuyến bay đã hoàn tất" << endl;
            return false;
        }
        if (cb.trangThai == 0)
        {
            cout << "Không thể chuyển trạng thái vì chuyến bay đã bị hủy" << endl;
            return false;
        }
        return true;

    case 3: // Hoàn tất
        if (!daKhoiHanh)
        {
            cout << "Không thể chuyển trạng thái vì chuyến bay chưa đến thời gian khởi hành" << endl;
            return false;
        }
        if (cb.trangThai == 0)
        {
            cout << "Không thể chuyển trạng thái vì chuyến bay đã bị hủy" << endl;
            return false;
        }
        return true;

    default:
        cout << "Trạng thái không hợp lệ" << endl;
        return false;
    }
}

//// Helper function to count booked seats
// int countBookedSeats(nodeVe* dsVe) {
//     int count = 0;
//     nodeVe* current = dsVe;
//     while (current != NULL) {
//         if (strlen(current->data.soCMND) != 0) {
//             count++;
//         }
//         current = current->next;
//     }
//     return count;
// }

//// Helper function to check if status transition is valid
// bool isValidStatusTransition(int currentStatus, int newStatus, ChuyenBay& cb) {
//     // Get current time and check if flight has departed
//     bool hasDeparted = hasFlightDeparted(cb.ngayGioKhoiHanh);
//
//     // Count booked seats
//     int bookedSeats = countBookedSeats(cb.dsVe);
//     int totalSeats = 0;
//     for (int i = 0; i < dsMayBay.soluongMayBay; ++i) {
//         if (strcmp(dsMayBay.nodes[i]->soHieuMB, cb.soHieuMB) == 0) {
//             totalSeats = dsMayBay.nodes[i]->soCho;
//             break;
//         }
//     }
//
//     switch (newStatus) {
//     case 0: // Hủy chuyến
//         return !hasDeparted && currentStatus != 3 && (currentStatus == 1 || currentStatus == 2);
//
//     case 1: // Còn vé
//         return !hasDeparted && currentStatus != 3 && currentStatus != 0 && bookedSeats < totalSeats;
//
//     case 2: // Hết vé
//         return !hasDeparted && currentStatus != 3 && currentStatus != 0 && bookedSeats == totalSeats;
//
//     case 3: // Hoàn tất
//         return hasDeparted && currentStatus != 0 && (currentStatus == 1 || currentStatus == 2);
//
//     default:
//         return false;
//     }
// }
// Hàm cập nhật trạng thái vé trong file
int main()
{
    cout << "Chuong trinh quan ly chuyen bay noi dia" << endl;
    docDanhSachMayBay();
    docDanhSachChuyenBay();
    docDanhSachHanhKhach();
    cout << "Da doc du lieu tu tep thanh cong!" << endl;
    kiemTra();
    cout << "Danh sach chuyen bay da duoc kiem tra!" << endl;

    system("pause");
    system("cls");
    /*nodeChuyenBay* current = head_DanhSachChuyenBay;
    while (current != NULL) {
        cout << "Ma CB: " << current->data.maCB
            << ", Noi den: " << current->data.sanBayDen
            << ", Trang thai: " << current->data.trangThai
            << ", So hieu MB: " << current->data.soHieuMB << endl;
        current = current->next;
    }*/
    // while (true) {
    //     char c = _getch(); // đọc phím không cần nhấn Enter
    //     if (c == 'f' || c == 'F')
    //         break;
    // }
    // hienThiMenu5();
    while (!thoat)
    {
        hienThiMenu4();
        int luaChon;
        string input;
        while (true)
        {
            cin >> input;
            if (checkSo(input))
            {
                luaChon = stoi(input);
                if (luaChon >= 0 && luaChon <= 15)
                {
                    break;
                }
                else
                {
                    cout << "Vui long chi nhap tu 0 den 15" << endl;
                }
            }
            else
            {
                cout << "Vui long chi nhap so nguyen!" << endl;
            }
        }
        xuLyLuaChon(luaChon);
        system("cls");
    }

    return 0;
}

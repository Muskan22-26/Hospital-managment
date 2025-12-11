#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>   // atoi
#include <limits>

using namespace std;

// ---------------- Patient ----------------
class Patient {
private:
    int id;
    string name;
    int age;
    string gender;
    string contact;
    string ailment;

public:
    Patient() : id(0), age(0) {}
    Patient(int _id, const string &_name, int _age, const string &_gender,
            const string &_contact, const string &_ailment)
        : id(_id), name(_name), age(_age), gender(_gender), contact(_contact), ailment(_ailment) {}

    // setters
    void setId(int x) { id = x; }
    void setName(const string &s) { name = s; }
    void setAge(int a) { age = a; }
    void setGender(const string &s) { gender = s; }
    void setContact(const string &s) { contact = s; }
    void setAilment(const string &s) { ailment = s; }

    // getters
    int getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    string getGender() const { return gender; }
    string getContact() const { return contact; }
    string getAilment() const { return ailment; }

    void print() const {
        cout << "Patient ID: " << id << "\n";
        cout << "  Name   : " << name << "\n";
        cout << "  Age    : " << age << "\n";
        cout << "  Gender : " << gender << "\n";
        cout << "  Contact: " << contact << "\n";
        cout << "  Ailment: " << ailment << "\n\n";
    }

    // CSV helpers (simple, commas in text replaced by ;)
    static string escape(const string &s) {
        string out = s;
        for (int i = 0; i < (int)out.size(); ++i)
            if (out[i] == ',') out[i] = ';';
        return out;
    }

    string toCSV() const {
        stringstream ss;
        ss << id << ',' << escape(name) << ',' << age << ',' << gender << ',' << contact << ',' << escape(ailment);
        return ss.str();
    }

    static Patient fromCSV(const string &line) {
        vector<string> parts;
        string cur;
        stringstream ss(line);
        while (getline(ss, cur, ',')) parts.push_back(cur);

        Patient p;
        if (parts.size() >= 6) {
            p.setId(atoi(parts[0].c_str()));
            p.setName(parts[1]);
            p.setAge(atoi(parts[2].c_str()));
            p.setGender(parts[3]);
            p.setContact(parts[4]);
            p.setAilment(parts[5]);
        }
        return p;
    }
};

// ---------------- Doctor ----------------
class Doctor {
private:
    int id;
    string name;
    string specialization;
    string contact;

public:
    Doctor() : id(0) {}
    Doctor(int _id, const string &_name, const string &_spec, const string &_contact)
        : id(_id), name(_name), specialization(_spec), contact(_contact) {}

    void setId(int x) { id = x; }
    void setName(const string &s) { name = s; }
    void setSpecialization(const string &s) { specialization = s; }
    void setContact(const string &s) { contact = s; }

    int getId() const { return id; }
    string getName() const { return name; }
    string getSpecialization() const { return specialization; }
    string getContact() const { return contact; }

    void print() const {
        cout << "Doctor ID: " << id << "\n";
        cout << "  Name         : " << name << "\n";
        cout << "  Specialization: " << specialization << "\n";
        cout << "  Contact      : " << contact << "\n\n";
    }

    string toCSV() const {
        stringstream ss;
        string nm = name; for (int i=0;i<(int)nm.size();++i) if (nm[i]==',') nm[i]=';';
        string sp = specialization; for (int i=0;i<(int)sp.size();++i) if (sp[i]==',') sp[i]=';';
        ss << id << ',' << nm << ',' << sp << ',' << contact;
        return ss.str();
    }

    static Doctor fromCSV(const string &line) {
        vector<string> parts;
        string cur;
        stringstream ss(line);
        while (getline(ss, cur, ',')) parts.push_back(cur);

        Doctor d;
        if (parts.size() >= 4) {
            d.setId(atoi(parts[0].c_str()));
            d.setName(parts[1]);
            d.setSpecialization(parts[2]);
            d.setContact(parts[3]);
        }
        return d;
    }
};

// ---------------- Appointment ----------------
class Appointment {
private:
    int id;
    int patientId;
    int doctorId;
    string date; // e.g. 2025-12-11
    string time; // e.g. 09:30

public:
    Appointment() : id(0), patientId(0), doctorId(0) {}
    Appointment(int _id, int pid, int did, const string &d, const string &t)
        : id(_id), patientId(pid), doctorId(did), date(d), time(t) {}

    void setId(int x) { id = x; }
    void setPatientId(int x) { patientId = x; }
    void setDoctorId(int x) { doctorId = x; }
    void setDate(const string &s) { date = s; }
    void setTime(const string &s) { time = s; }

    int getId() const { return id; }
    int getPatientId() const { return patientId; }
    int getDoctorId() const { return doctorId; }
    string getDate() const { return date; }
    string getTime() const { return time; }

    void print() const {
        cout << "Appointment ID: " << id << "\n";
        cout << "  Patient ID: " << patientId << "\n";
        cout << "  Doctor ID : " << doctorId << "\n";
        cout << "  Date      : " << date << "\n";
        cout << "  Time      : " << time << "\n\n";
    }

    string toCSV() const {
        stringstream ss;
        ss << id << ',' << patientId << ',' << doctorId << ',' << date << ',' << time;
        return ss.str();
    }

    static Appointment fromCSV(const string &line) {
        vector<string> parts;
        string cur;
        stringstream ss(line);
        while (getline(ss, cur, ',')) parts.push_back(cur);

        Appointment a;
        if (parts.size() >= 5) {
            a.setId(atoi(parts[0].c_str()));
            a.setPatientId(atoi(parts[1].c_str()));
            a.setDoctorId(atoi(parts[2].c_str()));
            a.setDate(parts[3]);
            a.setTime(parts[4]);
        }
        return a;
    }
};

// ---------------- Hospital (Manager) ----------------
class Hospital {
private:
    vector<Patient> patients;
    vector<Doctor> doctors;
    vector<Appointment> appointments;
    int nextPatientId;
    int nextDoctorId;
    int nextAppointmentId;

public:
    Hospital() {
        nextPatientId = 1001;
        nextDoctorId = 501;
        nextAppointmentId = 2001;
    }

    // Add patient (auto id)
    void addPatient() {
        string name, gender, contact, ailment;
        int age;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter patient name: "; getline(cin, name);
        cout << "Enter age: "; cin >> age;
        cout << "Enter gender: "; cin >> gender;
        cout << "Enter contact: "; cin >> contact;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter ailment: "; getline(cin, ailment);

        Patient p(nextPatientId, name, age, gender, contact, ailment);
        patients.push_back(p);
        cout << "Patient added with ID: " << nextPatientId << "\n\n";
        nextPatientId++;
    }

    void listPatients() const {
        if (patients.empty()) {
            cout << "No patients.\n\n"; return;
        }
        for (int i = 0; i < (int)patients.size(); ++i) patients[i].print();
    }

    Patient * findPatientById(int id) {
        for (int i = 0; i < (int)patients.size(); ++i)
            if (patients[i].getId() == id) return &patients[i];
        return NULL;
    }

    // Doctors
    void addDoctor() {
        string name, spec, contact;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter doctor name: "; getline(cin, name);
        cout << "Enter specialization: "; getline(cin, spec);
        cout << "Enter contact: "; getline(cin, contact);

        Doctor d(nextDoctorId, name, spec, contact);
        doctors.push_back(d);
        cout << "Doctor added with ID: " << nextDoctorId << "\n\n";
        nextDoctorId++;
    }

    void listDoctors() const {
        if (doctors.empty()) {
            cout << "No doctors.\n\n"; return;
        }
        for (int i = 0; i < (int)doctors.size(); ++i) doctors[i].print();
    }

    Doctor * findDoctorById(int id) {
        for (int i = 0; i < (int)doctors.size(); ++i)
            if (doctors[i].getId() == id) return &doctors[i];
        return NULL;
    }

    // Appointments
    void bookAppointment() {
        int pid, did;
        string date, time;
        cout << "Enter patient ID: "; cin >> pid;
        if (findPatientById(pid) == NULL) { cout << "Patient not found.\n\n"; return; }
        cout << "Enter doctor ID: "; cin >> did;
        if (findDoctorById(did) == NULL) { cout << "Doctor not found.\n\n"; return; }
        cout << "Enter date (YYYY-MM-DD): "; cin >> date;
        cout << "Enter time (HH:MM): "; cin >> time;

        // simple conflict check: same doctor same date+time
        for (int i = 0; i < (int)appointments.size(); ++i) {
            if (appointments[i].getDoctorId() == did &&
                appointments[i].getDate() == date &&
                appointments[i].getTime() == time) {
                cout << "Doctor already has appointment at that time.\n\n";
                return;
            }
        }

        Appointment a(nextAppointmentId, pid, did, date, time);
        appointments.push_back(a);
        cout << "Appointment booked with ID: " << nextAppointmentId << "\n\n";
        nextAppointmentId++;
    }

    void listAppointments() const {
        if (appointments.empty()) { cout << "No appointments.\n\n"; return; }
        for (int i = 0; i < (int)appointments.size(); ++i) appointments[i].print();
    }

    // Remove / cancel appointment by id
    void cancelAppointment() {
        int id; cout << "Enter appointment ID to cancel: "; cin >> id;
        for (int i = 0; i < (int)appointments.size(); ++i) {
            if (appointments[i].getId() == id) {
                appointments.erase(appointments.begin() + i);
                cout << "Appointment canceled.\n\n";
                return;
            }
        }
        cout << "Appointment not found.\n\n";
    }

    // Save & Load simple CSV files
    void saveAll(const string &folder = ".") {
        // patients.csv
        ofstream pf((folder + "/patients.csv").c_str());
        for (int i = 0; i < (int)patients.size(); ++i) pf << patients[i].toCSV() << "\n";
        pf.close();

ofstream df((folder + "/doctors.csv").c_str());
        for (int i = 0; i < (int)doctors.size(); ++i) df << doctors[i].toCSV() << "\n";
        df.close();

ofstream af((folder + "/appointments.csv").c_str());
        for (int i = 0; i < (int)appointments.size(); ++i) af << appointments[i].toCSV() << "\n";
        af.close();

        // ids
ofstream idf((folder + "/ids.cfg").c_str());
        idf << nextPatientId << "\n" << nextDoctorId << "\n" << nextAppointmentId << "\n";
        idf.close();

        cout << "Saved data to current folder.\n\n";
    }

    void loadAll(const string &folder = ".") {
        patients.clear(); doctors.clear(); appointments.clear();

ifstream pf((folder + "/patients.csv").c_str());
        string line;
        while (getline(pf, line)) {
            if (line.size() > 0) patients.push_back(Patient::fromCSV(line));
        }
        pf.close();

ifstream df((folder + "/doctors.csv").c_str());
        while (getline(df, line)) {
            if (line.size() > 0) doctors.push_back(Doctor::fromCSV(line));
        }
        df.close();

ifstream af((folder + "/appointments.csv").c_str());
        while (getline(af, line)) {
            if (line.size() > 0) appointments.push_back(Appointment::fromCSV(line));
        }
        af.close();

ifstream idf((folder + "/ids.cfg").c_str());
        if (idf.good()) {
            idf >> nextPatientId >> nextDoctorId >> nextAppointmentId;
        }
        idf.close();

        cout << "Loaded data (if files present).\n\n";
    }
};

// ---------------- Menu ----------------
void showMenu() {
    cout << "\n====== Hospital Management (OOP) ======\n";
    cout << "1. Add Patient\n";
    cout << "2. List Patients\n";
    cout << "3. Add Doctor\n";
    cout << "4. List Doctors\n";
    cout << "5. Book Appointment\n";
    cout << "6. List Appointments\n";
    cout << "7. Cancel Appointment\n";
    cout << "8. Save Data\n";
    cout << "9. Load Data\n";
    cout << "0. Exit\n";
    cout << "Choose: ";
}

int main() {
    Hospital H;
    // try load (optional)
    // H.loadAll();

    int choice;
    while (true) {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 1: H.addPatient(); break;
            case 2: H.listPatients(); break;
            case 3: H.addDoctor(); break;
            case 4: H.listDoctors(); break;
            case 5: H.bookAppointment(); break;
            case 6: H.listAppointments(); break;
            case 7: H.cancelAppointment(); break;
            case 8: H.saveAll(); break;
            case 9: H.loadAll(); break;
            case 0: cout << "Goodbye!\n"; return 0;
            default: cout << "Invalid choice.\n";
        }
    }
    return 0;
}


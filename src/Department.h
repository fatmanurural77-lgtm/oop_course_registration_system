/*
 * Dosya   : Enrollment.h
 * Yazar   : Esma Eylul Kayikci
 * Tarih   : 20.12.2026
 * Açıklama: Bolumdeki kullanicilari ve dersleri tutan Department sinifinin
 *           tanimi. Giriş dogrulama, ders arama, kredi sinirina gore kayit
 *           yonlendirme ve toplam kredi hesaplama islemlerini yurutur.
 */

#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <vector>
#include <string>

using namespace std;

class User;
class Course;
class Student;

class Department
{
	private:
		string name;
		vector<User*> users;
		vector<Course*> courses;

	public:
		User* login(const string& user, const string& pass);
		Course* findCourse(int courseID);
		void enroll(Student* s, int courseID);
		int totalCredits(int studentID);
};

#endif DEPARTMENT_H
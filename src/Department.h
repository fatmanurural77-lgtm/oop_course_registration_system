/*
 * Dosya   : Department.h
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

class User;
class Course;
class Student;

class Department
{
	private:
		std::string name;
		std::vector<User*> users;
		std::vector<Course*> courses;

	public:
		User* login(const std::string& user, const std::string& pass);
		Course* findCourse(int courseID);
		void enroll(Student* s, int courseID);
		int totalCredits(int studentID);
};

#endif // DEPARTMENT_H
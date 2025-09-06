/*!
 * This file is part of the project by AGBOKOUDJO Franck.
 *
 * (c) AGBOKOUDJO Franck <internationaleswebservices@gmail.com>
 * Phone: +229 01 67 25 18 86
 * LinkedIn: https://www.linkedin.com/in/internationales-web-apps-services-120520193/
 * Github: https://github.com/Agbokoudjo/
 * Company: INTERNATIONALES WEB APPS & SERVICES
 *
 * For more information, please feel free to contact the author.
 */

#ifndef DEF_FRACTION_H
#define DEF_FRACTION_H
#include <iosfwd>
#include <type_traits>
/**
 * @author AGBOKOUDJO Franck <internationaleswebservices@gmail.com>
 * @package <https://github.com/Agbokoudjo/>
 */
template<typename N, typename D>
class Fraction{
    public:
        // === Constructeurs ===
        Fraction();
        explicit Fraction(N const& val) ;//constructor a one argument
        explicit Fraction(std::string const& str); // TODO: parser une fraction depuis une chaîne
        Fraction(N const& num,D const& deno) ;//constructor a two arguments
        Fraction(Fraction<N,D> const& fract);//constructor of copy
        template<typename N2, typename D2>
        Fraction(Fraction<N2,D2> const& other) {
            m_num  = new N(static_cast<N>(*(other.m_num)));
            m_deno = new D(static_cast<D>(*(other.m_deno)));
        }

            // === Opérateurs d’affectation ===
        Fraction<N,D>& operator=(Fraction<N,D> const& af);
        Fraction<N,D>& operator=(Fraction<N,D>&& other) noexcept;

            // === Opérations arithmétiques ===
        Fraction<N,D>& operator +=(Fraction<N,D> const& add) ;//operator to addiction
        Fraction<N,D>& operator-=(Fraction<N,D> const& sub);//operator to subtraction
        Fraction<N,D>& operator *=(Fraction<N,D> const& mul);//operator to multiplication
        Fraction<N,D>& operator /=(Fraction<N,D> const& div) ;//operator to division

          // === Méthodes ===
        Fraction<N,D>& simplify(); // simplifier avec pgcd
        Fraction<N,D> inverse() const ;
        Fraction<N,D> pow(int const& n) const ;

        auto toDouble() const { return *(this->m_num) / *(this->m_deno); }

        // === Accesseurs ===
        
        N& getNum() const {return *(this->m_num) ;} 
        D& getDeno() const {return *(this->m_deno) ;}

        void setNum(N const& num) {
            if (this->m_num) delete m_num;   // libère l’ancien num si existant
            this->m_num = new N(num);        // alloue et copie la nouvelle valeur
        }

        void setDeno(D const& deno) {
            this->m_checkdeno();

            if (this->m_deno) delete m_deno;
            this->m_deno = new D(deno);
        }


        virtual ~Fraction() ;
    
        void in(std::istream& in);
        void print(std::ostream& out) const ;
        bool equality(Fraction<N,D> const& egal) const;
        // Comparaisons explicites
        bool strictInequalityLessThan(Fraction<N,D> const& other) const;

        bool strictInequalityGreaterThan(Fraction<N,D> const& other) const;

        bool inequalityLessOrEqual(Fraction<N,D> const& other) const;

        bool inequalityGreaterOrEqual(Fraction<N,D> const& other) const;

        bool inequalityNotEqual(Fraction<N,D> const& other) const;

    private:
        void m_checkdeno(D const& deno) ;
        void m_normalize() ;//normalised of the fraction
        void m_simplify() ;//simplify of the fraction ,private function
        N *m_num ;//numerator of the fraction
        D *m_deno ;//denominateur of fraction	  	
};

// ============================================================================
// Faire des opérations sur les fractions avec des entiers
// ============================================================================
template<typename N, typename D, typename T>
Fraction<std::common_type_t<N,D,T>, std::common_type_t<N,D,T>>
operator+(Fraction<N,D> const& add1, T const& som);

template<typename N, typename D, typename T>
Fraction<std::common_type_t<N,D,T>, std::common_type_t<N,D,T>>
operator+(T const& sominvers, Fraction<N,D> const& add1);

template<typename N, typename D, typename T>
Fraction<std::common_type_t<N,D,T>, std::common_type_t<N,D,T>>
operator-(T const& dif, Fraction<N,D> const& sub1);

template<typename N, typename D, typename T>
Fraction<std::common_type_t<N,D,T>, std::common_type_t<N,D,T>>
operator-(Fraction<N,D> const& sub1, T const& dif);

template<typename N, typename D, typename T>
Fraction<std::common_type_t<N,D,T>, std::common_type_t<N,D,T>>
operator*(Fraction<N,D> const& mult1, T const& fois2);

template<typename N, typename D, typename T>
Fraction<std::common_type_t<N,D,T>, std::common_type_t<N,D,T>>
operator*(T const& fois2, Fraction<N,D> const& mult1);

template<typename N, typename D, typename T>
Fraction<std::common_type_t<N,D,T>, std::common_type_t<N,D,T>>
operator/(Fraction<N,D> const& divi2, T const& rap2);

template<typename N, typename D, typename T>
Fraction<std::common_type_t<N,D,T>, std::common_type_t<N,D,T>>
operator/(T const& d1, Fraction<N,D> const& divi2);

// ============================================================================
// Faire des opérations entre fractions
// ============================================================================
template<typename N1, typename D1, typename N2, typename D2>
Fraction<std::common_type_t<N1,D1,N2,D2>, std::common_type_t<N1,D1,N2,D2>>
operator+(Fraction<N1,D1> const& add1, Fraction<N2,D2> const& add2);

template<typename N1, typename D1, typename N2, typename D2>
Fraction<std::common_type_t<N1,D1,N2,D2>, std::common_type_t<N1,D1,N2,D2>>
operator-(Fraction<N1,D1> const& sub1, Fraction<N2,D2> const& sub2);

template<typename N1, typename D1, typename N2, typename D2>
Fraction<std::common_type_t<N1,D1,N2,D2>, std::common_type_t<N1,D1,N2,D2>>
operator*(Fraction<N1,D1> const& mul1, Fraction<N2,D2> const& mul2);

template<typename N1, typename D1, typename N2, typename D2>
Fraction<std::common_type_t<N1,D1,N2,D2>, std::common_type_t<N1,D1,N2,D2>>
operator/(Fraction<N1,D1> const& div1, Fraction<N2,D2> const& div2);

// ============================================================================
// Affichage en console
// ============================================================================
template<typename N, typename D>
std::istream& operator>>(std::istream& in, Fraction<N,D>& fract);

template<typename N, typename D>
std::ostream& operator<<(std::ostream& flux, Fraction<N,D> const& fract);

// ============================================================================
// Comparaison des fractions
// ============================================================================
template<typename N1, typename D1, typename N2, typename D2>
bool operator==(Fraction<N1,D1> const& f1, Fraction<N2,D2> const& f2);

template<typename N, typename D, typename T>
bool operator==(Fraction<N,D> const& f1, T const& in1);

template<typename N, typename D, typename T>
bool operator==(T const& ins1, Fraction<N,D> const& f1);

template<typename N1, typename D1, typename N2, typename D2>
bool operator!=(Fraction<N1,D1> const& c1, Fraction<N2,D2> const& c2);

template<typename N, typename D, typename T>
bool operator!=(Fraction<N,D> const& c1, T const& div1);

template<typename N, typename D, typename T>
bool operator!=(T const& div1, Fraction<N,D> const& c1);

template<typename N1, typename D1, typename N2, typename D2>
bool operator<(Fraction<N1,D1> const& d1, Fraction<N2,D2> const& d2);

template<typename N, typename D, typename T>
bool operator<(Fraction<N,D> const& d1, T const& ins2);

template<typename N, typename D, typename T>
bool operator<(T const& ins2, Fraction<N,D> const& d1);

template<typename N1, typename D1, typename N2, typename D2>
bool operator>(Fraction<N1,D1> const& w1, Fraction<N2,D2> const& w2);

template<typename N, typename D, typename T>
bool operator>(Fraction<N,D> const& w1, T const& ins2);

template<typename N, typename D, typename T>
bool operator>(T const& ins2, Fraction<N,D> const& w1);

// -----------------------------
// Fraction <= Fraction / T
// -----------------------------
template<typename N1, typename D1, typename N2, typename D2>
bool operator<=(Fraction<N1,D1> const& f1, Fraction<N2,D2> const& f2) ;

template<typename N, typename D, typename T>
bool operator<=(Fraction<N,D> const& f1, T const& scalar);

template<typename N, typename D, typename T>
bool operator<=(T const& scalar, Fraction<N,D> const& f1);

// -----------------------------
// Fraction >= Fraction / T
// -----------------------------
template<typename N1, typename D1, typename N2, typename D2>
bool operator>=(Fraction<N1,D1> const& f1, Fraction<N2,D2> const& f2);

template<typename N, typename D, typename T>
bool operator>=(Fraction<N,D> const& f1, T const& scalar) ;
#endif
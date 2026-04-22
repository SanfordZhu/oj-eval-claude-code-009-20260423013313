#ifndef SJTU_VECTOR_HPP
#define SJTU_VECTOR_HPP

#include "exceptions.hpp"

namespace sjtu
{
	template<typename T>
	class vector
	{
		T *data_ = nullptr;
		size_t size_ = 0;
		size_t cap_ = 0;
		static T *alloc(size_t n){ return (T*)::operator new(sizeof(T)*n); }
		static void dealloc(T *p){ if(p) ::operator delete(p); }
		void destroy_range(size_t l, size_t r){ for(size_t i=l;i<r;++i) data_[i].~T(); }
		void reallocate(size_t new_cap){
			T *nd = alloc(new_cap);
			for(size_t i=0;i<size_;++i) new(nd+i) T(data_[i]);
			destroy_range(0,size_);
			dealloc(data_);
			data_ = nd; cap_ = new_cap;
		}
	public:
		class const_iterator;
		class iterator{
		public:
			using difference_type = long long;
			using value_type = T;
			using pointer = T*;
			using reference = T&;
			struct iterator_category{};
		private:
			vector<T> *owner = nullptr;
			size_t idx = 0;
			friend class vector<T>;
		public:
			iterator() = default;
			iterator(vector<T> *o,size_t i):owner(o),idx(i){}
			iterator operator+(const int &n) const { return iterator(owner, idx + (size_t)n); }
			iterator operator-(const int &n) const { return iterator(owner, idx - (size_t)n); }
			int operator-(const iterator &rhs) const {
				if(owner!=rhs.owner) throw invalid_iterator();
				return (int)(idx - rhs.idx);
			}
			iterator& operator+=(const int &n){ idx += (size_t)n; return *this; }
			iterator& operator-=(const int &n){ idx -= (size_t)n; return *this; }
			iterator operator++(int){ iterator tmp=*this; ++*this; return tmp; }
			iterator& operator++(){ ++idx; return *this; }
			iterator operator--(int){ iterator tmp=*this; --*this; return tmp; }
			iterator& operator--(){ --idx; return *this; }
			T& operator*() const{ return owner->data_[idx]; }
			bool operator==(const iterator &rhs) const { return owner==rhs.owner && idx==rhs.idx; }
			bool operator==(const const_iterator &rhs) const { return owner==(rhs.owner) && idx==(rhs.idx); }
			bool operator!=(const iterator &rhs) const { return !(*this==rhs); }
			bool operator!=(const const_iterator &rhs) const { return !(*this==rhs); }
		};
		class const_iterator{
		public:
			using difference_type = long long;
			using value_type = T;
			using pointer = const T*;
			using reference = const T&;
			struct iterator_category{};
		private:
			const vector<T> *owner = nullptr;
			size_t idx = 0;
			friend class vector<T>;
		public:
			const_iterator() = default;
			const_iterator(const vector<T> *o,size_t i):owner(o),idx(i){}
			const_iterator operator++(int){ const_iterator tmp=*this; ++*this; return tmp; }
			const_iterator& operator++(){ ++idx; return *this; }
			const_iterator operator--(int){ const_iterator tmp=*this; --*this; return tmp; }
			const_iterator& operator--(){ --idx; return *this; }
			const T& operator*() const{ return owner->data_[idx]; }
			bool operator==(const const_iterator &rhs) const { return owner==rhs.owner && idx==rhs.idx; }
			bool operator==(const iterator &rhs) const { return rhs==*this; }
			bool operator!=(const const_iterator &rhs) const { return !(*this==rhs); }
			bool operator!=(const iterator &rhs) const { return !(rhs==*this); }
		};

		vector() {}
		vector(const vector &other){
			if(other.size_){
				data_ = alloc(other.size_);
				cap_ = other.size_;
				for(size_t i=0;i<other.size_;++i) new(data_+i) T(other.data_[i]);
				size_ = other.size_;
			}
		}
		~vector(){ clear(); dealloc(data_); }
		vector &operator=(const vector &other){
			if(this==&other) return *this;
			clear();
			if(other.size_){
				if(cap_ < other.size_){ dealloc(data_); data_ = alloc(other.size_); cap_ = other.size_; }
				for(size_t i=0;i<other.size_;++i) new(data_+i) T(other.data_[i]);
			}
			size_ = other.size_;
			return *this;
		}
		T & at(const size_t &pos){ if(pos>=size_) throw index_out_of_bound(); return data_[pos]; }
		const T & at(const size_t &pos) const{ if(pos>=size_) throw index_out_of_bound(); return data_[pos]; }
		T & operator[](const size_t &pos){ if(pos>=size_) throw index_out_of_bound(); return data_[pos]; }
		const T & operator[](const size_t &pos) const{ if(pos>=size_) throw index_out_of_bound(); return data_[pos]; }
		const T & front() const{ if(size_==0) throw container_is_empty(); return data_[0]; }
		const T & back() const{ if(size_==0) throw container_is_empty(); return data_[size_-1]; }
		iterator begin(){ return iterator(this,0); }
		const_iterator begin() const{ return const_iterator(this,0); }
		const_iterator cbegin() const{ return const_iterator(this,0); }
		iterator end(){ return iterator(this,size_); }
		const_iterator end() const{ return const_iterator(this,size_); }
		const_iterator cend() const{ return const_iterator(this,size_); }
		bool empty() const{ return size_==0; }
		size_t size() const{ return size_; }
		void clear(){ destroy_range(0,size_); size_ = 0; }
		iterator insert(iterator pos, const T &value){
			if(pos.owner!=this) throw invalid_iterator();
			size_t i = pos.idx;
			if(size_==cap_) reallocate(cap_?cap_*2:1);
			for(size_t j=size_; j>i; --j){ new(data_+j) T(data_[j-1]); data_[j-1].~T(); }
			new(data_+i) T(value);
			++size_;
			return iterator(this,i);
		}
		iterator insert(const size_t &ind, const T &value){ if(ind>size_) throw index_out_of_bound(); return insert(iterator(this,ind), value); }
		iterator erase(iterator pos){
			if(pos.owner!=this || pos.idx>=size_) throw invalid_iterator();
			size_t i = pos.idx;
			data_[i].~T();
			for(size_t j=i; j+1<size_; ++j){ new(data_+j) T(data_[j+1]); data_[j+1].~T(); }
			--size_;
			return iterator(this,i);
		}
		iterator erase(const size_t &ind){ if(ind>=size_) throw index_out_of_bound(); return erase(iterator(this,ind)); }
		void push_back(const T &value){ if(size_==cap_) reallocate(cap_?cap_*2:1); new(data_+size_) T(value); ++size_; }
		void pop_back(){ if(size_==0) throw container_is_empty(); data_[size_-1].~T(); --size_; }
	};

}

#endif

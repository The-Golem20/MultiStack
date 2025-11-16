#pragma once

template<typename T>
class TMultiStack
{
private:
	T* pData;           // Указатель на массив данных
	int* pTops;         // Указатели вершин стеков
	int* pRanges;       // Границы стеков в массиве
	int stacksCount;    // Количество стеков
	int totalSize;      // Общий размер массива

public:
	TMultiStack() {
		pData = nullptr;
		pTops = nullptr;
		pRanges = nullptr;
		stacksCount = 0;
		totalSize = 0;
	}

	TMultiStack(int stacksCount, int totalSize) : stacksCount(stacksCount), totalSize(totalSize) {
		pData = new T[totalSize];

		pTops = new int[stacksCount];
		for (size_t i = 0; i < stacksCount; i++) {
			pTops[i] = -1;
		}

		pRanges = new int[stacksCount + 1];
		int size = totalSize / stacksCount;
		int overage = totalSize % stacksCount;
		pRanges[0] = 0;
		pRanges[stacksCount] = totalSize;
		for (int i = stacksCount - 1; i > 0; i--) {
			pRanges[i] = pRanges[i + 1] - size;
			if (i < overage) {
				pRanges[i] -= 1;
			}
		}
	}

	TMultiStack(const TMultiStack& other)
		: stacksCount(other.stacksCount), totalSize(other.totalSize), pData(new T[totalSize]), pTops(new int[stacksCount]), pRanges(new int[stacksCount + 1])
	{
		for (int i = 0; i < totalSize; i++) {
			pData[i] = other.pData[i];
		}
		for (int i = 0; i < stacksCount; i++) {
			pTops[i] = other.pTops[i];
		}
		for (int i = 0; i < stacksCount + 1; i++) {
			pRanges[i] = other.pRanges[i];
		}
	}

	TMultiStack(TMultiStack&& other) noexcept
		: stacksCount(other.stacksCount), totalSize(other.totalSize), pData(other.pData), pTops(other.pTops), pRanges(other.pRanges)
	{
		other.stacksCount = 0;
		other.totalSize = 0;
		other.pData = nullptr;
		other.pTops = nullptr;
		other.pRanges = nullptr;
	}

	~TMultiStack() {
		delete[] pData;
		delete[] pTops;
		delete[] pRanges;
	}

	int GetStacksCount() const {
		return stacksCount;
	}

	int GetTotalSize() const {
		return TotalSize;
	}

	TMultiStack operator=(const TMultiStack& other) const {
		if (this == &other) {
			return *this;
		}

		delete[] pData;
		delete[] pTops;
		delete[] pRanges;

		totalSize = other.totalSize;
		stacksCount = other.stacksCount;

		pData = new T(totalSize);
		pTops = new int[stacksCount];
		pRanges = new int[stacksCount + 1];

		for (int i = 0; i < totalSize; i++) {
			pData[i] = other.pData[i];
		}
		for (int i = 0; i < stacksCount; i++) {
			pTops[i] = other.pTops[i];
		}
		for (int i = 0; i < stacksCount + 1; i++) {
			pRanges[i] = other.pRanges[i];
		}

		return *this;
	}

	bool operator==(const TMultiStack& other) const {
		if (totalSize != other.totalSize) return false;
		if (stacksCount != other.stacksCount) return false;

		for (int i = 0; i < totalSize; i++) {
			if (pData[i] != other.pData[i]) return false;
		}
		for (int i = 0; i < stacksCount; i++) {
			if (pTops[i] != other.pTops[i]) return false;
		}
		for (int i = 0; i < stacksCount + 1; i++) {
			if (pRanges[i] != other.pRanges[i]) return false;
		}

		return true;
	}

	bool operator !=(const TMultiStack& other) const {
		if (*this == other) return false;
		else return true;
	}

	T& operator[](int globalIndex) {
		if (globalIndex < 0 || globalIndex >= totalSize) {
			throw std::out_of_range("Global index out of range");
		}

		for (int i = 0; i < stacksCount; i++) {
			if (globalIndex >= pRanges[i] && globalIndex <= pTops[i]) {
				return pData[globalIndex];  
			}
		}

		throw std::out_of_range("Element is not in any stack (garbage data)");
	}


	void Push(int stackIndex, const T& value) {
		if (stackIndex < 0 || stackIndex >= stacksCount) throw std::out_of_range("Invalid stack index");
		if (isFull(stackIndex)) {
			Repack(stackIndex);
		}
		pTops[stackIndex]++;
		pData[pTops[stackIndex]] = value;
	}

	T Pop(int stackIndex) {
		if (stackIndex < 0 || stackIndex >= stacksCount) throw std::out_of_range("Invalid stack index");
		if (isEmpty(stackIndex)) {
			throw std::underflow_error("Stack is empty");
		}
		T value = pData[pTops[stackIndex]];  
		pTops[stackIndex]--;                 
		return value;
	}

	bool isFull(int stackIndex) {
		return pTops[stackIndex] == pRanges[stackIndex + 1] - 1;
	}

	bool isEmpty(int StackIndex) {
		return pTops[StackIndex] < pRanges[StackIndex];
	}


	private:
	void Repack(int stackIndex) {
		int donor = -1;
		for (int i = 0; i < stacksCount; i++) {
			if (pTops[i] < pRanges[i + 1] - 1) {
				donor = i;
				break;
			}
		}
		if (donor == -1) {
			throw std::overflow_error("No free space available for repacking");
		}

		if (donor < stackIndex) {
			for (int i = pRanges[donor + 1]; i < pRanges[stackIndex + 1]; i++) {
				pData[i] = pData[i + 1];
			}
			for (int i = donor; i < stackIndex - 1; i++) {
				pRanges[i + 1]--;
			}
			for (int i = donor + 1; i <= stackIndex; i++) {
				pTops[i]--;
			}
		}
		else {
			for (int i = pRanges[donor + 1]; i > pRanges[stackIndex + 1]; i--) {
				pData[i] = pData[i - 1];
			}
			for (int i = donor; i > stackIndex + 1; i--) {
				pRanges[i]++;
			}
			for (int i = stackIndex + 1; i <= donor; i++) {
				pTops[i]++;
			}
		}
	}

	//я делаю новую ветку develop
};


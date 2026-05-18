#ifndef PRIORITY_QUEUE_HPP
#define PRIORITY_QUEUE_HPP

#include <list>
#include <stdexcept>

template<class T, class PriorityIndicator>
class PriorityQueue {
private:
	std::list<std::pair<T, PriorityIndicator>> listElements_;

public:

	explicit PriorityQueue() = default;

	void push(const T& element, const PriorityIndicator& priorityIndicator) {
		auto it = listElements_.begin();
		while ((it != listElements_.end()) && (it->second > priorityIndicator)) {
			++it;
		}
		listElements_.insert(it, std::make_pair(element, priorityIndicator));
	}

	std::pair<T, PriorityIndicator> pop() {
		if (listElements_.empty()) {
			throw std::runtime_error("Unable to invoke pop() method: priority queue is empty.");
		}
		std::pair<T, PriorityIndicator> pair = listElements_.back();
		listElements_.pop_back();
		return pair;
	}

	bool isEmpty() const {
		return listElements_.empty();
	}

};

#endif
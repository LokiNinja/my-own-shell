#ifndef REGISTRY_BASE_H_
#define REGISTRY_BASE_H_

#include <unordered_map>
#include <optional>
#include <functional>


template<typename K, typename V,
	typename Hash = std::hash<K>,
	typename Equal = std::equal_to<K>>
class registry_base {
public:
	virtual ~registry_base() = default;

	registry_base(const registry_base&) = delete;
	registry_base& operator=(const registry_base&) = delete;

	registry_base(registry_base&&) = delete;
	registry_base& operator=(registry_base&&) = delete;

	template <typename Key>
	std::optional<V> get(const Key& key) const {
		auto it = registry.find(key);

		if (it == registry.end())
			return std::nullopt;

		return it->second;
	}

	void add(K key, V value) {
		registry.insert_or_assign(std::move(key), std::move(value));
	}

	bool remove(const K& key) {
		return registry.erase(key) != 0;
	}

protected:
	registry_base() = default;

	std::unordered_map<K, V, Hash, Equal> registry;
};

#endif
template <typename R, typename... arguments>
struct basic_callable_object
{
  using return_type = R;

  virtual return_type invoke(arguments&&...) = 0;
  virtual ~basic_callable_object(void) {  }
};

template <typename T, typename R, typename... arguments>
class callable_object: public basic_callable_object<R, arguments...>
{
public:
  using object_type = T;
  using return_type = R;

public:
  callable_object(object_type&&);

public:
  return_type invoke(arguments&&...) override;

private:
  object_type m_object;
};

template <typename S>
class func;

#include <memory>

template <typename R, typename... arguments>
class func<R(arguments...)>
{
public:
  using return_type = R;

public:
  template <typename object_type>
  func(object_type&&);

public:
  return_type operator()(arguments...) const;

private:
  std::unique_ptr<basic_callable_object<return_type, arguments...>> m_func_ptr;
};

#include <print>

void show(void) { std::println("Hello, world!"); }
auto add(int x, int y)->decltype(x + y) { return x + y; }

int main(void)
{
  func<void(void)> f(show);
  f();

  func<int(int, int)> g(add);
  std::println("{}", g(1, 2));
}

template <typename T, typename R, typename... arguments>
callable_object<T, R, arguments...>::callable_object(typename callable_object<T, R, arguments...>::object_type &&object):
  m_object { std::forward<typename callable_object<T, R, arguments...>::object_type>(object) } {  }

template <typename T, typename R, typename... arguments>
typename callable_object<T, R, arguments...>::return_type
callable_object<T, R, arguments...>::invoke(arguments&& ...args)
{ return this->m_object(std::forward<arguments>(args)...); }

template <typename R, typename... arguments> template <typename object_type>
func<R(arguments...)>::func(object_type &&object):
  m_func_ptr { std::make_unique<callable_object<object_type, R, arguments...>>(std::forward<object_type>(object)) } {  }

template <typename R, typename... arguments>
typename func<R(arguments...)>::return_type func<R(arguments...)>::operator()(arguments ...args) const
{ return this->m_func_ptr->invoke(std::forward<arguments>(args)...); }

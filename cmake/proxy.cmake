# 封装代理设置函数
function(set_proxy)
    set(HTTP_PROXY "http://127.0.0.1:7890")
    set(HTTPS_PROXY "http://127.0.0.1:7890")
    # 处理 HTTP 代理
    # 同时设置小写和大写环境变量，兼容不同工具的读取习惯
    set(ENV{http_proxy} "${HTTP_PROXY}")
    set(ENV{HTTP_PROXY} "${HTTP_PROXY}")
    message(STATUS "设置 HTTP 代理: ${HTTP_PROXY}")

    # 处理 HTTPS 代理
    set(ENV{https_proxy} "${HTTPS_PROXY}")
    set(ENV{HTTPS_PROXY} "${HTTPS_PROXY}")
    message(STATUS "设置 HTTPS 代理: ${HTTPS_PROXY}")

endfunction()


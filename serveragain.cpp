#include <iostream>
#include <boost/asio.hpp>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>
#include <boost/asio/signal_set.hpp>
class server {
    private:
        std::string writedata = "hi user\n";
        boost::asio::io_context io;
        boost::asio::ip::tcp::acceptor acceptor;
        boost::asio::awaitable<void> client_handler(boost::asio::ip::tcp::socket socket) {
            char data[1024];
            std::size_t n = co_await socket.async_read_some(boost::asio::buffer(data), boost::asio::use_awaitable);
            std::cout << "received data: \n" << std::string(data, n) << std::endl;
            co_await socket.async_write_some(boost::asio::buffer(writedata), boost::asio::use_awaitable);
        }
        boost::asio::awaitable<void> listener(uint16_t port) {
            boost::asio::ip::tcp::endpoint endpoint(boost::asio::tcp::v4(), port);
            acceptor.open(endpoint.protocol());
            acceptor.bind(endpoint);
            acceptor.listen();
            for (;;) {
                boost::asio::ip::tcp::socket socket = co_await acceptor.async_accept();
                std::cout << "client connected: " << socket.remote_endpoint() << std::endl;
                boost::asio::co_spawn(io, client_handler(std::move(socket)), boost::asio::detached);
            }
        }
    public:
        void init_server(uint16_t port) {
            boost::asio::signal_set signals(io, SIGINT, SIGTERM);
            signals.async_wait([&](auto, auto) {
                std::cout << "shuting down serv";
                io.stop();
            });
            boost::asio::co_spawn(io, listener(port), boost::asio::detached);
            io.run();
        }
};
int main() {
    server s;
    s.init_server(8080);
    return 0;
}

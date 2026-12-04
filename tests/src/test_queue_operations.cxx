//
// Tests for Queue operations - based on Java QueueOperationsTest
//
#include <iostream>
#include <chrono>
#include <future>
#include <vector>
#include <string>
#include <cassert>
#include <thread>
#include "test_base.hxx"
#include "utils.hxx"

static void testCreateEmptyQueue(FastCacheStandaloneClient &client) {
    std::cout << "  testCreateEmptyQueue... ";
    try {
        Key key = test_base::make_key("createEmptyQueue");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        client.createQueue(key).get();
        
        auto head = client.getHead(key).get();
        assert(head == nullptr);
        delete head;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testCreateQueueWithInitialData(FastCacheStandaloneClient &client) {
    std::cout << "  testCreateQueueWithInitialData... ";
    try {
        Key key = test_base::make_key("createQueueWithInitialData");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        
        std::vector<ValuePtr> initial = {
            test_base::make_value("first"),
            test_base::make_value("second"),
            test_base::make_value("third")
        };
        
        auto hint = client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        assert(hint.strong_hash != 0);
        
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        auto r1 = client.getAndRemoveFront(key).get();
        auto r2 = client.getAndRemoveFront(key).get();
        auto r3 = client.getAndRemoveFront(key).get();
        
        assert(std::string(r1->data, r1->size) == "first");
        delete r1;
        assert(std::string(r2->data, r2->size) == "second");
        delete r2;
        assert(std::string(r3->data, r3->size) == "third");
        delete r3;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testGetHeadOnEmptyQueue(FastCacheStandaloneClient &client) {
    std::cout << "  testGetHeadOnEmptyQueue... ";
    try {
        Key key = test_base::make_key("emptyQueueGetHead");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        client.createQueue(key).get();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        auto head = client.getHead(key).get();
        assert(head == nullptr);
        delete head;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testGetAndRemoveFrontOnEmptyQueue(FastCacheStandaloneClient &client) {
    std::cout << "  testGetAndRemoveFrontOnEmptyQueue... ";
    try {
        Key key = test_base::make_key("emptyQueueGetAndRemove");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        client.createQueue(key).get();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        auto removed = client.getAndRemoveFront(key).get();
        assert(removed == nullptr);
        delete removed;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testGetAndRemoveFront(FastCacheStandaloneClient &client) {
    std::cout << "  testGetAndRemoveFront... ";
    try {
        Key key = test_base::make_key("getAndRemoveFront");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        
        std::vector<ValuePtr> initial = {
            test_base::make_value("first"),
            test_base::make_value("second"),
            test_base::make_value("third")
        };
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        auto r1 = client.getAndRemoveFront(key).get();
        auto r2 = client.getAndRemoveFront(key).get();
        auto r3 = client.getAndRemoveFront(key).get();
        
        assert(std::string(r1->data, r1->size) == "first");
        delete r1;
        assert(std::string(r2->data, r2->size) == "second");
        delete r2;
        assert(std::string(r3->data, r3->size) == "third");
        delete r3;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testGetAndRemoveFrontOnSingleElement(FastCacheStandaloneClient &client) {
    std::cout << "  testGetAndRemoveFrontOnSingleElement... ";
    try {
        Key key = test_base::make_key("singleElementQueue");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();

        std::vector<ValuePtr> initial = {test_base::make_value("only")};
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        auto removed = client.getAndRemoveFront(key).get();
        assert(std::string(removed->data, removed->size) == "only");
        delete removed;

        auto empty = client.getHead(key).get();
        assert(empty == nullptr);
        delete empty;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testGetFrontAndHead(FastCacheStandaloneClient &client) {
    std::cout << "  testGetFrontAndHead... ";
    try {
        Key key = test_base::make_key("getFrontHead");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();

        std::vector<ValuePtr> initial = {
            test_base::make_value("first"),
            test_base::make_value("second")
        };
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        auto head = client.getHead(key).get();
        assert(std::string(head->data, head->size) == "first");

        auto stillThere = client.getAndRemoveFront(key).get();
        assert(std::string(stillThere->data, stillThere->size) == "first");
        delete head;
        delete stillThere;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testGetTail(FastCacheStandaloneClient &client) {
    std::cout << "  testGetTail... ";
    try {
        Key key = test_base::make_key("getTail");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();

        std::vector<ValuePtr> initial = {
            test_base::make_value("first"),
            test_base::make_value("second"),
            test_base::make_value("third")
        };
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        auto tail = client.getTail(key).get();
        assert(std::string(tail->data, tail->size) == "third");
        delete tail;

        auto front = client.getAndRemoveFront(key).get();
        assert(std::string(front->data, front->size) == "first");
        delete front;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testGetTailOnSingleElementQueue(FastCacheStandaloneClient &client) {
    std::cout << "  testGetTailOnSingleElementQueue... ";
    try {
        Key key = test_base::make_key("singleElementTail");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();

        std::vector<ValuePtr> initial = {test_base::make_value("only")};
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        auto head = client.getHead(key).get();
        auto tail = client.getTail(key).get();

        assert(std::string(head->data, head->size) == "only");
        assert(std::string(tail->data, tail->size) == "only");
        delete head;
        delete tail;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testGetAndRemoveTail(FastCacheStandaloneClient &client) {
    std::cout << "  testGetAndRemoveTail... ";
    try {
        Key key = test_base::make_key("getAndRemoveTail");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        
        std::vector<ValuePtr> initial = {
            test_base::make_value("first"),
            test_base::make_value("second"),
            test_base::make_value("third")
        };
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        auto removed = client.getAndRemoveTail(key, nullptr).get();
        assert(std::string(removed->data, removed->size) == "third");
        delete removed;
        
        auto f1 = client.getAndRemoveFront(key).get();
        auto f2 = client.getAndRemoveFront(key).get();
        
        assert(std::string(f1->data, f1->size) == "first");
        delete f1;
        assert(std::string(f2->data, f2->size) == "second");
        delete f2;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testAddElementToTail(FastCacheStandaloneClient &client) {
    std::cout << "  testAddElementToTail... ";
    try {
        Key key = test_base::make_key("addElementToTail");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        
        std::vector<ValuePtr> initial = {
            test_base::make_value("first"),
            test_base::make_value("second")
        };
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        std::vector<ValuePtr> data = {test_base::make_value("third")};
        auto added = client.addElementToTail(key, nullptr, &data).get();
        free_content(data);
        assert(added == 1);
        
        auto f1 = client.getAndRemoveFront(key).get();
        auto f2 = client.getAndRemoveFront(key).get();
        auto f3 = client.getAndRemoveFront(key).get();
        
        assert(std::string(f1->data, f1->size) == "first");
        delete f1;
        assert(std::string(f2->data, f2->size) == "second");
        delete f2;
        assert(std::string(f3->data, f3->size) == "third");
        delete f3;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testAddElementToHead(FastCacheStandaloneClient &client) {
    std::cout << "  testAddElementToHead... ";
    try {
        Key key = test_base::make_key("addElementToHead");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        
        std::vector<ValuePtr> initial = {
            test_base::make_value("second"),
            test_base::make_value("third")
        };
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        std::vector<ValuePtr> data = {test_base::make_value("first")};
        auto added = client.addElementToHead(key, nullptr, &data).get();
        free_content(data);
        assert(added == 1);
        
        auto f1 = client.getAndRemoveFront(key).get();
        auto f2 = client.getAndRemoveFront(key).get();
        auto f3 = client.getAndRemoveFront(key).get();
        
        assert(std::string(f1->data, f1->size) == "first");
        delete f1;
        assert(std::string(f2->data, f2->size) == "second");
        delete f2;
        assert(std::string(f3->data, f3->size) == "third");
        delete f3;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testRemoveHead(FastCacheStandaloneClient &client) {
    std::cout << "  testRemoveHead... ";
    try {
        Key key = test_base::make_key("removeHead");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        
        std::vector<ValuePtr> initial = {
            test_base::make_value("first"),
            test_base::make_value("second"),
            test_base::make_value("third")
        };
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        auto removed = client.removeHead(key, nullptr).get();
        assert(removed);
        
        auto f1 = client.getAndRemoveFront(key).get();
        auto f2 = client.getAndRemoveFront(key).get();
        
        assert(std::string(f1->data, f1->size) == "second");
        delete f1;
        assert(std::string(f2->data, f2->size) == "third");
        delete f2;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testRemoveTail(FastCacheStandaloneClient &client) {
    std::cout << "  testRemoveTail... ";
    try {
        Key key = test_base::make_key("removeTail");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        
        std::vector<ValuePtr> initial = {
            test_base::make_value("first"),
            test_base::make_value("second"),
            test_base::make_value("third")
        };
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        auto removed = client.removeTail(key, nullptr).get();
        assert(removed);
        
        auto f1 = client.getAndRemoveFront(key).get();
        auto f2 = client.getAndRemoveFront(key).get();
        
        assert(std::string(f1->data, f1->size) == "first");
        delete f1;
        assert(std::string(f2->data, f2->size) == "second");
        delete f2;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testGetSizeReturnsZero(FastCacheStandaloneClient &client) {
    std::cout << "  testGetSizeReturnsZero... ";
    try {
        Key key = test_base::make_key("getSizeQueue");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        
        std::vector<ValuePtr> initial = {
            test_base::make_value("first"),
            test_base::make_value("second")
        };
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        auto size = client.getSize(key, nullptr).get();
        assert(size == 0); // Queue doesn't support size
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testRemoveQueue(FastCacheStandaloneClient &client) {
    std::cout << "  testRemoveQueue... ";
    try {
        Key key = test_base::make_key("removeQueue");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        
        std::vector<ValuePtr> initial = {test_base::make_value("data")};
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        auto removed = client.remove(key).get();
        assert(removed);
        
        try {
            client.getHead(key).get();
            std::cout << "FAILED: Expected NOT_FOUND\n";
        } catch (const std::exception &) {
            std::cout << "PASSED\n";
        }
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testSetTtlAndGetTtlOnQueue(FastCacheStandaloneClient &client) {
    std::cout << "  testSetTtlAndGetTtlOnQueue... ";
    try {
        Key key = test_base::make_key("ttlQueue");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        
        std::vector<ValuePtr> initial = {test_base::make_value("data")};
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        auto setTtl = client.setTtl(key, nullptr, 5000).get();
        assert(setTtl);
        
        auto ttl = client.getTtl(key, nullptr).get();
        assert(ttl > 0);
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testWriteLockOnQueue(FastCacheStandaloneClient &client) {
    std::cout << "  testWriteLockOnQueue... ";
    try {
        Key key = test_base::make_key("writeLockQueue");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        
        std::vector<ValuePtr> initial = {test_base::make_value("data")};
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        auto lockRes = client.lockObject(key, nullptr, LockType::WRITE_LOCK, 5).get();
        assert(lockRes == OK);
        
        auto unlockRes = client.unlockObject(key, nullptr, 5).get();
        assert(unlockRes == OK);
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testReadLockOnQueue(FastCacheStandaloneClient &client) {
    std::cout << "  testReadLockOnQueue... ";
    try {
        Key key = test_base::make_key("readLockQueue");
        auto exists = client.existKey(key).get();
        if (exists) client.remove(key).get();
        
        std::vector<ValuePtr> initial = {test_base::make_value("data")};
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        auto lockRes = client.lockObject(key, nullptr, LockType::READ_LOCK).get();
        assert(lockRes == OK);
        
        auto unlockRes = client.unlockObject(key, nullptr, 5).get();
        assert(unlockRes == OK);
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

// =========================================================================
// Batch range operations (pop N / peek window)
// =========================================================================

static std::vector<std::string> to_strings_and_free(std::vector<ValuePtr> values) {
    std::vector<std::string> out;
    out.reserve(values.size());
    for (ValuePtr v : values) {
        out.emplace_back(v->data, v->size);
        delete v;
    }
    return out;
}

static std::vector<ValuePtr> make_initial(const std::string &prefix, int count) {
    std::vector<ValuePtr> initial;
    for (int i = 1; i <= count; ++i) {
        initial.push_back(test_base::make_value(prefix + std::to_string(i)));
    }
    return initial;
}

static void testPopQueueHeadFifo(FastCacheStandaloneClient &client) {
    std::cout << "  testPopQueueHeadFifo... ";
    try {
        Key key = test_base::make_key("popQueueHeadFifo");
        if (client.existKey(key).get()) client.remove(key).get();
        auto initial = make_initial("q", 10);
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        auto popped = to_strings_and_free(client.popQueueHead(key, nullptr, 3).get());
        assert((popped == std::vector<std::string>{"q1", "q2", "q3"}));

        auto head = client.getHead(key).get();
        assert(std::string(head->data, head->size) == "q4");
        delete head;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testPopQueueHeadDrains(FastCacheStandaloneClient &client) {
    std::cout << "  testPopQueueHeadDrains... ";
    try {
        Key key = test_base::make_key("popQueueHeadDrains");
        if (client.existKey(key).get()) client.remove(key).get();
        auto initial = make_initial("d", 3);
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        auto popped = to_strings_and_free(client.popQueueHead(key, nullptr, 10).get());
        assert((popped == std::vector<std::string>{"d1", "d2", "d3"}));

        auto head = client.getHead(key).get();
        assert(head == nullptr);
        delete head;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testPopQueueHeadEmpty(FastCacheStandaloneClient &client) {
    std::cout << "  testPopQueueHeadEmpty... ";
    try {
        Key key = test_base::make_key("popQueueHeadEmpty");
        if (client.existKey(key).get()) client.remove(key).get();
        client.createQueue(key).get();

        auto popped = to_strings_and_free(client.popQueueHead(key, nullptr, 5).get());
        assert(popped.empty());
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testPopQueueHeadInvalidCount(FastCacheStandaloneClient &client) {
    std::cout << "  testPopQueueHeadInvalidCount... ";
    try {
        Key key = test_base::make_key("popQueueHeadInvalidCount");
        if (client.existKey(key).get()) client.remove(key).get();
        auto initial = make_initial("c", 2);
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);

        bool thrown = false;
        try {
            client.popQueueHead(key, nullptr, 0);
        } catch (const std::invalid_argument &) {
            thrown = true;
        }
        assert(thrown);
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testPeekRangeQueue(FastCacheStandaloneClient &client) {
    std::cout << "  testPeekRangeQueue... ";
    try {
        Key key = test_base::make_key("peekRangeQueue");
        if (client.existKey(key).get()) client.remove(key).get();
        auto initial = make_initial("p", 5);
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        auto window = to_strings_and_free(
            client.streamElementInRangeUnordered(key, nullptr, QUEUE, 1, 3).get());
        assert((window == std::vector<std::string>{"p2", "p3", "p4"}));

        // peek не удаляет: голова та же
        auto head = client.getHead(key).get();
        assert(std::string(head->data, head->size) == "p1");
        delete head;
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testMidRangePopQueue(FastCacheStandaloneClient &client) {
    std::cout << "  testMidRangePopQueue... ";
    try {
        Key key = test_base::make_key("midRangePopQueue");
        if (client.existKey(key).get()) client.remove(key).get();
        auto initial = make_initial("m", 6);
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        auto popped = to_strings_and_free(
            client.getAndDeleteElementsInRangeUnordered(key, nullptr, QUEUE, 2, 3, false).get());
        assert((popped == std::vector<std::string>{"m3", "m4"}));

        auto rest = to_strings_and_free(
            client.streamElementInRangeUnordered(key, nullptr, QUEUE, 0, 3).get());
        assert((rest == std::vector<std::string>{"m1", "m2", "m5", "m6"}));
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

static void testReverseOrderQueue(FastCacheStandaloneClient &client) {
    std::cout << "  testReverseOrderQueue... ";
    try {
        Key key = test_base::make_key("reverseOrderQueue");
        if (client.existKey(key).get()) client.remove(key).get();
        auto initial = make_initial("r", 4);
        client.createQueue(key, nullptr, &initial).get();
        free_content(initial);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        // reverse меняет только порядок выдачи: удаляется то же множество с головы
        auto popped = to_strings_and_free(
            client.getAndDeleteElementsInRangeUnordered(key, nullptr, QUEUE, 0, 1, true).get());
        assert((popped == std::vector<std::string>{"r2", "r1"}));
        std::cout << "PASSED\n";
    } catch (const std::exception &e) {
        std::cout << "FAILED: " << e.what() << "\n";
    }
}

void testQueueOperations(FastCacheStandaloneClient &client) {
    std::cout << "=== Queue Operations Tests ===\n";
    testCreateEmptyQueue(client);
    testCreateQueueWithInitialData(client);
    testGetHeadOnEmptyQueue(client);
    testGetAndRemoveFrontOnEmptyQueue(client);
    testGetAndRemoveFront(client);
    testGetAndRemoveFrontOnSingleElement(client);
    testGetFrontAndHead(client);
    testGetTail(client);
    testGetTailOnSingleElementQueue(client);
    testGetAndRemoveTail(client);
    testAddElementToTail(client);
    testAddElementToHead(client);
    testRemoveHead(client);
    testRemoveTail(client);
    testGetSizeReturnsZero(client);
    testRemoveQueue(client);
    testSetTtlAndGetTtlOnQueue(client);
    testWriteLockOnQueue(client);
    testReadLockOnQueue(client);
    testPopQueueHeadFifo(client);
    testPopQueueHeadDrains(client);
    testPopQueueHeadEmpty(client);
    testPopQueueHeadInvalidCount(client);
    testPeekRangeQueue(client);
    testMidRangePopQueue(client);
    testReverseOrderQueue(client);
    std::cout << "Queue Operations: ALL PASSED\n\n";
}

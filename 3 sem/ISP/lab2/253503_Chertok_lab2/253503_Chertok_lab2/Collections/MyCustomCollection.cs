using System;
using System.Collections;
using System.Collections.Generic;
using System.Linq;
using System.Reflection;
using System.Text;
using System.Threading.Tasks;
using _253502_Chertok_lab2.Interfaces;
using _253502_Chertok_lab2.Exprecions;

namespace _253502_Chertok_lab2.Collections
{
    public class MyCustomCollection<T>
        : ICustomCollection<T>, IEnumerable<T>
    {
        private class Node
        {
            private T data;
            private Node? next;
            public Node(T inf)
            {
                data = inf;
            }
            public T Data
            {
                get { return data; }
                set { data = value; }
            }
            public Node? Next
            {
                get { return next; }
                set { next = value; }
            }
        }
        private Node? current;
        private Node? begin;
        private Node? end;
        private int count;
        public int Count => count;
        public MyCustomCollection()
        {
            current = null;
            begin = null;
            end = null;
            count = 0;
        }
        public void Add(T item)
        {
            count++;
            if (end == null)
            {
                end = new Node(item);
                //
                //end.Next = begin;
                //
                begin = end;
                current = begin;
                return;
            }
            end.Next = new Node(item);
            end = end.Next;
            //
            //end.Next = begin;
            //
        }
        public T Current()
        {
            if (current == null)
            {
                throw new IndexOutOfRangeException("Pointer points to the end of collection");
            }
            else
            {
                return current.Data;
            }
        }
        private Node? FindbyPoineter(Node? pointer)
        {
            Node? pointertosearch = begin;
            int counttosearch = 0;
            while (pointertosearch != null || counttosearch != count)
            {
                if (pointertosearch == pointer)
                {
                    break;
                }
                counttosearch++;
                pointertosearch = pointertosearch.Next;
            }
            if(counttosearch == count)
            {
                pointertosearch = null;
            }
            return pointertosearch;
        }
        private Node? FindbyData(T item)
        {
            Node? pointertosearch = begin;
            int counttosearch = 0;
            while (pointertosearch != null || counttosearch != count)
            {
                if (pointertosearch.Data.Equals(item))
                {
                    break;
                }
                counttosearch++;
                pointertosearch = pointertosearch.Next;
            }
            if(counttosearch == count)
            {
                pointertosearch = null;
            }
            return pointertosearch;
        }
        private Node? FindbyIndex(int index)
        {
            Node? pointertosearch = begin;
            int indextosearch = 0;
            while (indextosearch != index)
            {
                pointertosearch = pointertosearch.Next;
                indextosearch++;
            }

            return pointertosearch;
        }
        private void RemovePointer(Node? pointer)
        {
            if (pointer == null)
            {
                throw new NotFound("Value is not in the collection");
            }
            if (count == 1)
            {
                begin = null;
                end = null;
                current = null;
                count = 0;
            }
            else if (pointer == begin)
            {
                begin = begin.Next;
                if (pointer == current)
                {
                    current = begin;
                }
                count--;
                return;
            }
            Node? pointertoremove = FindbyPoineter(pointer);
            pointertoremove.Next = pointer.Next;
            count--;
            if (pointer == end)
            {
                end = pointertoremove;
            }
            if (pointer == current)
            {
                current = pointertoremove;
            }
        }
        public void Next()
        {
            if (current == null)
            {
                throw new IndexOutOfRangeException("Pointer points to the end of collection");
            }
            current = current.Next;
        }
        public void Remove(T item)
        {
            if (count == 0)
            {
                throw new NotFound("Collection is empty");
            }
            else
            {
                Node? pointer = FindbyData(item);
                RemovePointer(pointer);
            }
        }
        public T RemoveCurrent()
        {
            if (current == null)
            {
                throw new IndexOutOfRangeException();
            }
            else
            {
                T inf = current.Data;
                RemovePointer(current);
                return inf;
            }
        }
        public void Reset()
        {
            current = begin;
        }
        public T this[int index]
        {
            get
            {
                if (index < 0 || index > count - 1)
                {
                    throw new IndexOutOfRangeException();
                }
                else
                {
                    Node searchPointer = begin;

                    while (index-- > 0)
                    {
                        searchPointer = searchPointer.Next;
                    }

                    return searchPointer.Data;
                    //return FindbyIndex(index).Data;
                }
            }
            set
            {
                if (index < 0 || index > count - 1)
                {
                    throw new IndexOutOfRangeException();
                }
                else
                {
                    Node searchPointer = begin;

                    while (index-- > 0)
                    {
                        searchPointer = searchPointer.Next;
                    }

                    searchPointer.Data = value;
                    //FindbyIndex(index).Data = value;
                }
            }
        }
        public IEnumerator<T> GetEnumerator()
        {
            Node node = begin;
            while (node != null)
            {
                yield return node.Data;
                node = node.Next;
            }
        }
        IEnumerator IEnumerable.GetEnumerator()
        {
            return GetEnumerator();
        }
        public MyCustomCollection<T> GetAll()
        {
            MyCustomCollection<T> collection = new MyCustomCollection<T>();
            for (int i = 0; i < count; i++)
            {
                collection.Add(this[i]);
            }
            return collection;
        }
    }
}

using System;
using System.Collections.Generic;
using System.Linq;
using System.Reflection;
using System.Text;
using System.Threading.Tasks;
using _253502_Chertok_lab1.Interfaces;

namespace _253502_Chertok_lab1.Collections
{
    public class MyCustomCollection<T>
        : ICustomCollection<T>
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
                throw new IndexOutOfRangeException();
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
                pointertosearch = pointertosearch.Next;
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
                pointertosearch = pointertosearch.Next;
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
            }
            return pointertosearch;
        }
        private void RemovePointer(Node? pointer)
        {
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
                throw new IndexOutOfRangeException();
            }
            current = current.Next;
        }
        public void Remove(T item)
        {
            if (count == 0)
            {
                return;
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

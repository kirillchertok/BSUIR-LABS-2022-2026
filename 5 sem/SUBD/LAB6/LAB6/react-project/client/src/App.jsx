import { Route, Router, Routes } from 'react-router-dom'
import Home from './pages/home/home'
import { observer } from "mobx-react-lite";
import { useContext, useEffect } from 'react';
import { Context } from './store/store-context';
import Products from './pages/products/products';
import Admin from './pages/admin/admin';
import Worker from './pages/worker/worker';

function App() {
  const { store } = useContext(Context)

  useEffect(() => {
    if (localStorage.getItem('id')){
      const id = localStorage.getItem('id')
      const response = store.refresh(id) 
    }
  }, [store, ])

  return (
    <>
      <Routes>
        <Route path='/' element={<Home />} />
        <Route path='/products' element={<Products />} />
        <Route path='/admin' element={<Admin />} />
        <Route path='/worker' element={<Worker /> } />
      </Routes>
    </>
  )
}

export default observer(App)

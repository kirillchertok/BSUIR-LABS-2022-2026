import { useContext, useEffect, useState } from 'react'
import './header.css'
import { Context } from '../../store/store-context'
import { observer } from "mobx-react-lite";
import { Link } from 'react-router-dom';
import {googleLogout, useGoogleLogin} from "@react-oauth/google";
import axios from "axios";

const Header = () => {
    const { store } = useContext(Context)

    return (
        <header id="header">
            <nav id="header-navbar">
                <div id='left-nav-btns'>
                    <Link to='/'>
                    <button 
                        className='left-btns'
                        >
                        Home
                    </button>
                    </Link>
                    <Link to='/products'>
                    <button 
                        className='left-btns'
                        >
                        Products
                    </button>
                    </Link>
                    {localStorage.getItem('role') === 'admin' && (
                        <>
                            <Link to='/admin'>
                            <button 
                                className='left-btns'
                            >
                                Admin
                            </button>
                            </Link>
                        </>
                    )}
                    {localStorage.getItem('role') === 'worker' && (
                        <>
                            <Link to='/worker'>
                            <button 
                                className='left-btns'
                            >
                                Worker
                            </button>
                            </Link>
                        </>
                    )}
                </div>
                <div id='right-nav-btns'>
                    {store.isAuth ? (
                        <>
                            <div>
                                <button
                                    className='right-btns'
                                    onClick={() => {
                                        store.logout(store.user.customer_id)
                                    }}
                                >
                                Logout
                                </button>
                            </div>
                        </>
                    ) : (
                        <>
                            <div>
                                <button
                                    className='right-btns'
                                    onClick={() => store.setIsOpenAuth(true)}
                                >
                                Login
                                </button>
                            </div>
                        </>
                    )}
                </div>
            </nav>
        </header>
    )
}

export default observer(Header)
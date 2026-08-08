import axios from 'axios';

const api = axios.create({ baseURL: import.meta.env.VITE_API_URL || 'http://localhost:3000/api' });

export function setAuthToken(token: string | null) {
  if (token) api.defaults.headers.common.Authorization = `Bearer ${token}`;
  else delete api.defaults.headers.common.Authorization;
  if (token) localStorage.setItem('token', token); else localStorage.removeItem('token');
  // notify app about auth change
  try { window.dispatchEvent(new CustomEvent('auth-changed')); } catch (e) { /* ignore */ }
}

// initialize from localStorage
const t = localStorage.getItem('token');
if (t) setAuthToken(t);

export default api;
